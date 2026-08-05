function reactiveMethod(arr, method, notify) {
    const nativeMethod = arr[method];

    arr[method] = function (...args) {
        const result = nativeMethod.apply(this, args);

        /* 
            FIX Code for batching updates
            I think via queue microtask, we can batch updates to avoid multiple re-rendering
        */

        notify();

        return result;
    };
}

/* 
    Reactivity
*/
const Reactivity = {
    /* Allocate new reactivity js array */
    newArray(initArr = []) {
        // initialize
        const arr = [...initArr];

        const subscribers = [];

        // Notify function
        const notify = () => {
            //console.log('subs: ', subscribers);
            subscribers.forEach(cb => cb(arr));
        };

        // Add callback for subscribe
        arr.subscribe = function (callback) {
            subscribers.push(callback);
        };

        arr.removeAt = function (index) {
            if (this.length <= index || index < 0) {
                return;
            }

            this.splice(index, 1);
        };

        arr.replaceAt = function (index, newValue) {
            if (this.length <= index || index < 0) {
                return;
            }

            this[index] = newValue;
            notify();
        };

        arr.clear = function () {
            this.splice(0, this.length);
        };

        // override native array methods to notify subscribers
        [
            "push",
            "pop",
            "shift",
            "unshift",
            "splice",
            "sort",
            "reverse"
        ].forEach(method => {
            reactiveMethod(arr, method, notify);
        });

        arr.__rvx_array__ = true;

        return arr;
    },

    /* Allocate new reactivity js string */
    newString(initStr = '') {
        let value = initStr;

        const subscribers = [];

        // Notify function
        const notify = () => {
            console.log('string subs: ', subscribers);
            subscribers.forEach(cb => cb(value));
        };

        const stringWrapper = {

            // Get string value
            get() {
                return value;
            },

            // Set new value
            set(newStringValue) {
                if (newStringValue === value)
                    return;

                value = newStringValue;
                notify();
            },

            /* Subscribe to reactivity */
            subscribe(callback) {
                subscribers.push(callback)
            },

            __rvx_flat_type_data__: true,
            __rvx_string__: true
        };

        ['includes', 'slice', 'split', 'toUpperCase', 'toLowerCase', 'trim', 'charAt', 'indexOf'].forEach(method => {
            stringWrapper[method] = (...args) => value[method](...args);
        });

        return stringWrapper;
    },

    /* Allocate new reactivity js number */
    newNumber(initialValue = 0) {
        if(typeof initialValue !== 'number') {
            throw new Error('Initial value must be a number!');
        }

        let numValue = initialValue;

        const subscribers = [];

        // Notify function
        const notify = () => {
            console.log('newNumber subs: ', subscribers);
            subscribers.forEach(cb => cb(numValue));
        };

        const numberWrapper = {
            // Get string value
            get() {
                return numValue;
            },

            // Set new value
            set(newNumberValue) {
                if (newNumberValue === numValue)
                    return;

                numValue = newNumberValue;
                notify();
            },

            /* Subscribe to reactivity */
            subscribe(callback) {
                subscribers.push(callback)
            },
            __rvx_flat_type_data__: true,
            __rvx_number__: true
        };

        return numberWrapper;
    },


}

export const newArray = Reactivity.newArray;
export const newString = Reactivity.newString;
export const newNumber = Reactivity.newNumber;