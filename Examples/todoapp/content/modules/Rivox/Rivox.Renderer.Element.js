import { Rivox } from './index.js'
import { RendererUtils } from './Rivox.Renderer.Utils.js'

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

            if (RendererUtils.isReactivityState(child)) {
                const slot = Rivox.createSlot();

                slot.mount(element);

                if (Array.isArray(child)) {
                    child.forEach(item => {
                        const node = Rivox.mount(item);
                        slot.insert(node);
                    });
                }
                else {
                    const node = Rivox.mount(child.get());
                    slot.insert(node);
                }

                child.subscribe((value) => {
                    slot.clear();

                    // If reactivity array
                    if (Array.isArray(child)) {
                        value.forEach(item => {
                            const node = Rivox.mount(item);
                            slot.insert(node);
                        });
                    }
                    else {
                        const node = Rivox.mount(value);
                        slot.insert(node);
                    }
                });

                return;
            }

            const node = Rivox.mount(child);

            if (node?.__rivox__slot) {
                node.mount(element);

                if (node.pendingInitial)
                    node.insert(node.pendingInitial);

                return;
            }

            if (node === undefined) {
                console.log("node is undefined!");
                return;
            }

            element.appendChild(node);
        });
    },

    ApplySingleProp(element, key, value) {
        // Special case for class
        if (key.startsWith('on')) {
            //console.log('event name: ', key + ' and ', value);

            if (key === 'onClick')
                element.addEventListener('click', value);
            else if (key === 'oninput')
                element.addEventListener('input', value);
        }
        else if (key === 'class')
            element.className = value;

        else if (key === 'value')
            element[key] = value;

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
            //console.log('type: ', typeof value +  '' + ' prop value: ', JSON.stringify(value, null, 2));
            if (value.__rvx_flat_type_data__) {
                this.ApplySingleProp(element, key, value.get());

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