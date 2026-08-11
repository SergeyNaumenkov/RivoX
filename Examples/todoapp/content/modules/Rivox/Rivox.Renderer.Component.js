import { Rivox } from './index.js'

const RendererComponentUtils = {
    buildComponent(component) {
        // get instance of component
        const instance = component;

        // call 'setup' function
        if (instance.setup)
            instance.setup();

        // first pass render of component
        const renderNode = instance.render();
        const domNode = Rivox.mount(renderNode);

        // Bind onMount function
        if (instance.onMount)
            queueMicrotask(() => instance.onMount());

        return { dom: domNode, instance: instance };
    },
}

export const RendererComponent = {
    createComponent(vnode) {
        const { dom, instance } = RendererComponentUtils.buildComponent(vnode.component(vnode.props));
        return dom;
    },

    createDynamicComponent(vnode) {
        if (vnode.component() === null) {
            return document.createDocumentFragment();
        }

        let currentInstance = null;

        const { dom, instance } = RendererComponentUtils.buildComponent(vnode.component()(vnode.props));

        // Create slot
        const slot = Rivox.createSlot();

        slot.pendingInitial = dom;

        // save instance 
        currentInstance = instance;

        // Subscribe
        slot.effect = vnode.component.subscribe(component => {

            // UnMount prev component 
            if (currentInstance && currentInstance.onUnMount)
                currentInstance.onUnMount();

            const { dom, instance } = RendererComponentUtils.buildComponent(component(vnode.props));

            currentInstance = instance;

            slot.clear();
            slot.insert(dom);
        });

        return slot;
    }
}