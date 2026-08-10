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

    createReactivityChildren(element, child) {
        // Create slot
        const slot = Rivox.createSlot();

        // mount element in slot
        slot.mount(element);

        // Check type of child
        if (typeof child === 'function') {
            // Create effect for tracking of variable
            Rivox.createEffect(() => {
                // Cleear slot
                slot.clear();

                // Compile node
                const node = Rivox.mount(child());

                // Insert compiled node in slot 
                slot.insert(node);
            });
        }
        else {
            // compile node
            const node = Rivox.mount(child.get());
            slot.insert(node);
        }
    },

    mountRegularChildren(element, child) {
        // Compile node
        const node = Rivox.mount(child);

        // Check maybe its slot
        if (node?.__rivox__slot) {
            // mount node
            node.mount(element);

            if (node.pendingInitial)
                node.insert(node.pendingInitial);

            return null;
        }

        return node;
    },

    createElementChildren(vnode, element) {
        vnode.children.forEach(child => {

            // Create reactivity child
            if (RendererUtils.isReactivityState(child)) {
                this.createReactivityChildren(element, child);
                return;
            }

            const node = this.mountRegularChildren(element, child);
            if (node === null || node === undefined)
                return;

            element.appendChild(node);
        });
    },

    ApplySingleProp(element, key, value) {
        // Special case for class
        if (key.startsWith('on')) {
            const eventName = key.slice(2).toLowerCase();
            element.addEventListener(eventName, value);
            return;
        }
        else if (key === 'class') {
            element.className = value;
            return;
        }
        else if (key === 'value') {
            element[key] = value;
            return;
        }
        else if (key in element.style) {
            element.style[key] = value;
            return;
        }
        else if (key === 'innerHTML') {
            element.innerHTML = value;
            return;
        }
        else if (key === 'textContent') {
            element.textContent = value;
            return;
        }
        else if (key in element) {
            element[key] = value;
            return;
        }

        // Set attribute
        element.setAttribute(key, value);
    },

    applyProps(element, props) {
        for (const [key, value] of Object.entries(props)) {

            if (key.startsWith('on')) {
                this.ApplySingleProp(element, key, value);
                continue;
            }

            const isReactiveGetter = typeof value === 'function';
            const isReactiveWrapper = value && typeof value.get === 'function';

            if (isReactiveGetter || isReactiveWrapper) {
                Rivox.createEffect(() => {
                    const vvv = isReactiveGetter ? value() : value.get();
                    //console.log('Reactive prop: ', key + ' value: ', vvv);
                    this.ApplySingleProp(element, key, vvv);
                });
                continue;
            }

            // Apply props for element
            this.ApplySingleProp(element, key, value);
        }
    },
}