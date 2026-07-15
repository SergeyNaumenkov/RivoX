// main namespace for runtime generating
const RVX_Gen = {

    // Create DOM from Virtual Tree recived from compiler
    CreateDom: function (virtualTree) {
        // console.log("tree:", virtualTree);

        if (typeof virtualTree === 'function' &&
            virtualTree.__rvx_state) {
            const node = this.CreateTextNode(virtualTree());
            virtualTree.subscribe((value) => {
                node.textContent = value;
            });
            return node;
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
                return;
            }

            const c = this.CreateDom(child)
            if (c) {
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
    }
}