// main namespace for runtime generating
const RVX_Gen = {

    // Create DOM from Virtual Tree recived from compiler
    CreateDom: function (virtualTree) {
        if (typeof virtualTree === 'function' &&
            virtualTree.__rvx_state) {
            const node = this.CreateTextNode(virtualTree());
            virtualTree.subscribe((value) => {
                node.textContent = value;
            });
            return node;
        }

        if (virtualTree.type) {

            const slot = Rivox.createSlot();
            slot.component = this.CreateDom(virtualTree.component(virtualTree.componentProps));

            virtualTree.slotVariable.subscribe(({ component, props }) => {
                slot.replace(component, props);
            });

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
                c.insert(c.component);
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
    }
}