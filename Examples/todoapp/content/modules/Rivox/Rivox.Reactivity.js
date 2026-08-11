/* 
    Effect module
*/
const effectStack = [];
let activeEffect = null;

function cleanupEffectDeps(effect) {
    effect.deps.forEach(depSet => depSet.delete(effect));
    effect.deps.length = 0;
}

export function createEffect(fn) {
    const effect = () => {
        if(!effect.active)
            return;

        cleanupEffectDeps(effect);

        // registration self as active effect
        effectStack.push(effect);
        activeEffect = effect;

        try {
            fn();
        } finally {
            effectStack.pop();
            activeEffect = effectStack[effectStack.length - 1] || null;
        }
    };

    effect.deps = [];
    effect.active = true;

    effect.stop = () => {
        if(!effect.active)
            return;

        console.log("effect stopped");

        cleanupEffectDeps(effect);
        effect.active = false;
    };

    effect();

    return effect;
}

function track(depsMap, key) {
    if (!activeEffect) return; // reading outside an effect — nothing to track

    if (!depsMap.has(key)) depsMap.set(key, new Set());
    const depSet = depsMap.get(key);

    depSet.add(activeEffect);
    activeEffect.deps.push(depSet); // effect remembers which sets it joined — needed for cleanup
}

function trigger(depsMap, key) {
    const depSet = depsMap.get(key);
    if (!depSet) 
        return;

    // copy before iterating — if effects re-add themselves to this same Set
    // during iteration, mutating a Set mid-forEach can skip/loop entries
    [...depSet].forEach(effect => {
        if(!effect.active){
            return;
        }

        effect();
    });
}

function reactiveMethod(arr, method, depsMap) {
    const nativeMethod = arr[method];

    arr[method] = function (...args) {
        const result = nativeMethod.apply(this, args);

        /* 
            FIX: batch updates (e.g. via queueMicrotask) to avoid
            multiple re-renders when several array methods run in a row
        */
        trigger(depsMap, 'value');

        return result;
    };
}

/* 
    Shared factory for "flat" reactive primitives: string / number / boolean.
    All three need the exact same shape (get/set/subscribe + track/trigger),
    they only differ in the type check and any extra methods bolted on top.
*/
function createFlatReactive(initValue, { typeName, validator, markers = {} }) {
    if (!validator(initValue)) {
        throw new Error(`Initial value must be a ${typeName}!`);
    }

    let value = initValue;
    const depsMap = new Map();

    const wrapper = {
        get() {
            track(depsMap, 'value');
            return value;
        },

        set(newValue) {
            if (newValue === value) return;
            value = newValue;
            trigger(depsMap, 'value');
        },

        /* Subscribe to reactivity (kept for code outside the render path) */
        subscribe(callback) {
            createEffect(() => callback(wrapper.get()));
        },

        __rvx_flat_type_data__: true,
        ...markers
    };

    return wrapper;
}

/* 
    Reactivity
*/
const Reactivity = {
    /* Allocate new reactive JS array */
    newArray(initArr = []) {
        if (!Array.isArray(initArr)) {
            throw new Error('Initial value must be an array!');
        }

        const arr = [...initArr];
        const depsMap = new Map();

        arr.removeAt = function (index) {
            if (this.length <= index || index < 0) return;
            this.splice(index, 1);
        };

        arr.replaceAt = function (index, newValue) {
            if (this.length <= index || index < 0) return;
            this[index] = newValue;
            trigger(depsMap, 'value');
        };

        arr.clear = function () {
            this.splice(0, this.length);
        };

        [
            "push",
            "pop",
            "shift",
            "unshift",
            "splice",
            "sort",
            "reverse"
        ].forEach(method => {
            reactiveMethod(arr, method, depsMap);
        });

        const proxy = new Proxy(arr, {
            get(target, key) {
                track(depsMap, 'value');
                return target[key];
            },

            set(target, key, value) {
                if (target[key] === value) return true;
                target[key] = value;
                trigger(depsMap, 'value');
                return true;
            }
        });

        /* Subscribe to reactivity (kept for code outside the render path) */
        Object.defineProperty(proxy, 'subscribe', {
            value: (callback) => createEffect(() => callback(proxy)),
            enumerable: false
        });

        Object.defineProperty(proxy, '__rvx_array__', {
            value: true,
            enumerable: false
        });

        return proxy;
    },

    /* Allocate new reactive JS object */
    newObject(initObj = {}) {
        const obj = { ...initObj };
        const depsMap = new Map();

        const proxy = new Proxy(obj, {
            get(target, property) {
                track(depsMap, property);
                return target[property];
            },

            set(target, property, value) {
                if (target[property] === value) return true;
                target[property] = value;
                trigger(depsMap, property);
                return true;
            }
        });

        /* Subscribe to reactivity (kept for code outside the render path) */
        Object.defineProperty(proxy, 'subscribe', {
            value: (callback) => createEffect(() => callback(proxy)),
            enumerable: false
        });

        Object.defineProperty(proxy, '__rvx_object__', {
            value: true,
            enumerable: false
        });

        return proxy;
    },

    /* Allocate new reactive JS string */
    newString(initStr = '') {
        const wrapper = createFlatReactive(initStr, {
            typeName: 'string',
            validator: v => typeof v === 'string',
            markers: { __rvx_string__: true }
        });

        ['includes', 'slice', 'split', 'toUpperCase', 'toLowerCase', 'trim', 'charAt', 'indexOf']
            .forEach(method => {
                // call through wrapper.get() (not a closed-over var) so each
                // call re-tracks the read, same as any other access would
                wrapper[method] = (...args) => wrapper.get()[method](...args);
            });

        return wrapper;
    },

    /* Allocate new reactive JS number */
    newNumber(initialValue = 0) {
        return createFlatReactive(initialValue, {
            typeName: 'number',
            validator: v => typeof v === 'number',
            markers: { __rvx_number__: true }
        });
    },

    /* Allocate new reactive boolean */
    newBoolean(initialValue = false) {
        return createFlatReactive(initialValue, {
            typeName: 'boolean',
            validator: v => typeof v === 'boolean',
            markers: { __rvx_boolean__: true }
        });
    },

    /* 
        Creating a single array with reactive variables in one line, e.g.
        const [arr, str, num] = Rivox.createMany([], "str", 12)
    */
    createMany(...values) {
        if (values.length < 2)
            throw new Error('[createMany]: The number of reactive variables must be more than one!');

        return values.map(value => {
            if (typeof value === 'string') return Reactivity.newString(value);
            if (typeof value === 'number') return Reactivity.newNumber(value);
            if (typeof value === 'boolean') return Reactivity.newBoolean(value);
            if (Array.isArray(value)) return Reactivity.newArray(value);
            if (value !== null && typeof value === 'object') return Reactivity.newObject(value);
            throw new Error('[createMany]: Unknown initial value!');
        });
    },

    /* 
        Single source of truth for "is this a reactive value the renderer
        needs to wrap in createEffect": a getter function, a flat wrapper
        (string/number/boolean), or an object/array proxy.
    */
    isReactive(value) {
        if (typeof value === 'function') return true;
        if (value == null) return false;
        if (value.__rvx_flat_type_data__) return true;
        if (value.__rvx_object__ || value.__rvx_array__) return true;
        return false;
    }
};

export const newArray = Reactivity.newArray;
export const newObject = Reactivity.newObject;
export const newString = Reactivity.newString;
export const newNumber = Reactivity.newNumber;
export const newBoolean = Reactivity.newBoolean;
export const createMany = Reactivity.createMany;
export const isReactive = Reactivity.isReactive;