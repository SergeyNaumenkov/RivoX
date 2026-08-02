import { Rivox } from './index.js'

export const RendererElement = {

    createDomElement(vnode) {
        // create dom element
        const element = document.createElement(vnode.tag);

        // Apply props
        this.applyProps(element, vnode.props);

        // Create children for element
        this.createElementChildren(vnode, element);

        return element;
    },

    createElementChildren(vnode, element) {
        vnode.children.forEach(child => {
            const node = Rivox.mount(child);

            if (node?.__rivox__slot) {
                node.mount(element);

                if (node.pendingInitial)
                    node.insert(node.pendingInitial);

                return;
            }

            if(node === undefined)
            {
                console.log("node is undefined!");
                return;
            }

            element.appendChild(node);
        });
    },

    ApplySingleProp(element, key, value) {
        // Special case for class
        if (key.startsWith('on')) {
            element.addEventListener('click', value);
        }
        else if (key === 'class')
            element.className = value;

        // Style
        else if (key in element.style)
            element.style[key] = value;

        else if (key === 'innerHTML')
            element.innerHTML = value;

        else if (key === 'textContent')
            element.textContent = value;

        // Property
        else if (key in element)
            element[key] = value;

        // Attribute
        else
            element.setAttribute(key, value);
    },

    applyProps(element, props) {
        for (const [key, value] of Object.entries(props)) {
            if (typeof value === 'function' && value.__rvx_state__) {
                this.ApplySingleProp(element, key, value());

                // Add subscribe for reactivity var
                value.subscribe((value) => {
                    this.ApplySingleProp(element, key, value);
                });

                continue;
            }

            // Apply props for element
            this.ApplySingleProp(element, key, value);
        }
    },
}