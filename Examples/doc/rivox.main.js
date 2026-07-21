// main namespace for runtime generating
const RVX_Gen = {

    // Create DOM from Virtual Tree recived from compiler
    CreateDom: function (virtualTree) {

        //console.log("vt: ",virtualTree);

        if (typeof virtualTree === 'function' &&
            virtualTree.__rvx_state) {
            const node = this.CreateTextNode(virtualTree());
            virtualTree.subscribe((value) => {
                node.textContent = value;
            });
            return node;
        }

        if (virtualTree.type === 'rivox-slot-component') {

            const slot = Rivox.createSlot();
            slot.component = this.CreateDom(virtualTree.component(virtualTree.componentProps));

            virtualTree.slotVariable.subscribe(({ component, props }) => {
                slot.replace(component, props);
            });

            return slot;
        }
        else if (virtualTree.type === 'rivox-slot-if-condition') {

            console.log("d: ", virtualTree);

            const slot = Rivox.createSlot();

            const buildBranch = () => {
                const array = virtualTree.condition();
                return array.map(n => RVX_Gen.CreateDom(n));
            };

            if (virtualTree.variable.get())
                slot.component = buildBranch();

            virtualTree.variable.subscribe((show) => {
                slot.clear();
                if (show) {
                    const nodes = buildBranch();
                    nodes.forEach(n => RVX_Gen.insertChild(slot, n));
                }
            });

            return slot;
        }
        else if (virtualTree.type === 'rivox-slot-for') {
            const slot = Rivox.createSlot();

            const isReactive = typeof virtualTree.variable === 'function' && virtualTree.variable.__rvx_state;
            const getList = () => isReactive ? virtualTree.variable.get() : virtualTree.variable;

            const buildItems = () => {
                const list = getList();
                const nested = list.map((item, index) => virtualTree.renderItem(item, index));
                return nested.flat().map(n => RVX_Gen.CreateDom(n));
            }

            slot.component = buildItems();

            if (isReactive) {
                virtualTree.variable.subscribe(() => {
                    slot.clear();
                    buildItems().forEach(node => slot.insert(node));
                });
            }


            return slot;
        }

        if (this.CheckTypeOfElement(virtualTree, "string"))
            return this.CreateTextNode(virtualTree);

        // create element
        const el = this.CreateElement(virtualTree.tag);

        // Apply props
        this.ApplyProps(virtualTree.props, el);

        // Create childs
        const childrens = virtualTree.children || [];
        this.CreateChildren(childrens, el);

        

        return el;
    },

    InsertNode: function (parentSlot, node) {
        if (node instanceof RivoxSlot)
            node.mount(parentSlot.end.parentNode ? parentSlot.end.parentNode : null);
        else
            parentSlot.insert(node);
    },

    CreateElement: function (tagName) {
        return document.createElement(tagName);
    },

    ApplySingleProp: function (element, key, value) {
        // Special case for class
        if (key === 'class')
            element.className = value;

        // Style
        else if (key in element.style)
            element.style[key] = value;

        // Property
        else if (key in element)
            element[key] = value;

        // Attribute
        else
            element.setAttribute(key, value);
    },

    ApplyProps: function (props, element) {
        for (const [key, value] of Object.entries(props)) {
            if (typeof value === 'function' &&
                value.__rvx_state) {

                // apply
                this.ApplySingleProp(element, key, value());

                // Subscribe
                value.subscribe((newValue) => {
                    this.ApplySingleProp(element, key, newValue);
                });

                continue;
            }

            this.ApplySingleProp(element, key, value);
        }
    },

    insertChild: function (parentSlot, child) {
        if (child instanceof RivoxSlot) {
            child.mountBefore(parentSlot.end.parentNode, parentSlot.end);
            if (Array.isArray(child.component))
                child.component.forEach(n => this.insertChild(child, n));
            else if (child.component)
                this.insertChild(child, child.component);
        }
        else {
            parentSlot.insert(child);
        }
    },

    CreateChildren: function (childList, parentElement) {
        //console.log('Resolving childs!');
        childList.forEach(child => {
            if (child === undefined || child === null)
                return;

            if (Array.isArray(child)) {
                this.CreateChildren(child, parentElement);
                return
            }

            const c = this.CreateDom(child)
            if (c instanceof RivoxSlot) {

                c.mount(parentElement);

                if (Array.isArray(c.component)) {
                    // array node. for if for and etc
                    c.component.forEach(node => this.insertChild(c, node));
                }
                else {
                    // Single node
                    this.insertChild(c, c.component);
                }
            }
            else {
                parentElement.appendChild(c);
            }
        });
    },

    CheckTypeOfElement: function (element, type) {
        return typeof element === type;
    },

    CreateTextNode: function (text) {
        return document.createTextNode(text);
    }
}

function h(tag, props, ...children) {
    return {
        tag,
        props: props || {},
        children: children.flat()
    };
}

class RivoxSlot {
    constructor() {
        this.start = document.createComment('!-')
        this.end = document.createComment('-!')

        this.nodes = [];
        this.component;
    }

    mount(parentNode) {
        parentNode.appendChild(this.start);
        parentNode.appendChild(this.end);
    }

    mountBefore(parentNode, refNode) {
        parentNode.insertBefore(this.start, refNode);
        parentNode.insertBefore(this.end, refNode);
    }

    insert(component) {
        this.end.parentNode.insertBefore(component, this.end);
    }

    replace(component, props) {
        this.clear();

        const compiled = RVX_Gen.CreateDom(component(props));
        this.insert(compiled);
    }

    clear() {

        let node = this.start.nextSibling;

        while (node !== this.end) {
            const next = node.nextSibling;
            node.remove();
            node = next;
        }

        this.nodes = [];
    }
}

const Rivox = {
    createState(initialValue) {
        let value = initialValue;

        const state = () => {
            return value;
        };

        state.set = (newValue) => {
            value = newValue;

            state.subscribers.forEach(cb => {
                cb(value);
            });
        };

        state.get = () => {
            return value;
        }

        state.subscribers = [];

        state.subscribe = (callback) => {
            state.subscribers.push(callback);
        };

        state.__rvx_state = true;

        return state;
    },

    /* Allow new dynamic component ref */
    componentRef: function (initialComponent, initialProps = {}) {
        let current = {
            component: initialComponent,
            props: initialProps
        };

        const subscribers = [];

        return {
            get: () => current.component,
            getProps: () => current.props,

            Change: (component, props = {}) => {
                current = { component, props }
                subscribers.forEach(cb => cb(current));
            },

            subscribe: (callback) => {
                subscribers.push(callback);
            },

            __rvx_component_ref: true
        };
    },

    mountIf: function (variable, condition) {
        return {
            type: 'rivox-slot-if-condition',
            variable: variable,
            condition: condition
        }
    },

    mountFor: function (variable, renderItem) {
        return {
            type: 'rivox-slot-for',
            variable: variable,
            renderItem
        }
    },

    mountDynamicComponent: function (componentRef) {
        return {
            type: 'rivox-slot-component',
            component: componentRef.get(),
            slotVariable: componentRef,
            componentProps: componentRef.getProps()
        }
    },

    createSlot: function () {
        return new RivoxSlot();
    },

    mountedCallbacks: new Map(),
    regOnMount: function(component, func)
    {
        if(!this.mountedCallbacks.has(component))
        {
            this.mountedCallbacks.set(component,[]);
        }

        this.mountedCallbacks
            .get(component)
            .push(func);
    },

    runMounted: function(component)
    {
        const callbacks = this.mountedCallbacks.get(component);

        if(!callbacks)
            return;

        for(const callback of callbacks)
        {
            callback();
        }

        this.mountedCallbacks.delete(component);
    }
}