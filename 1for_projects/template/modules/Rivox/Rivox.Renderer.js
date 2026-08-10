import { RendererElement as RendererElement } from './Rivox.Renderer.Element.js'
import { RendererComponent } from './Rivox.Renderer.Component.js'
import { IfCondition } from './Rivox.If.js'
import { For } from './Rivox.For.js'
import { RendererUtils } from './Rivox.Renderer.Utils.js'

let gSavedOnMounts = new Map();

const Renderer = {
    mount(vnode) {
        if (vnode === null || vnode === undefined)
        {
            console.warn("[Runtime] vnode is null.");
            return document.createComment('null vnode');
        }

        // Check if it reactivity var
        if (RendererUtils.isReactivityState(vnode)) {
            const vvnode = vnode?.__rvx_flat_type_data__ ? vnode.get() : vnode;

            const textNode = document.createTextNode(vvnode);

            vnode.subscribe((value) => {
                textNode.textContent = value;
            });

            return textNode;
        }

        if (Array.isArray(vnode)) {
            const fragment = document.createDocumentFragment();

            vnode.forEach(node => {
                fragment.appendChild(this.mount(node));
            });

            return fragment;
        }

        // if node is string 
        // insert text node
        if (typeof vnode === 'string' || typeof vnode === 'number')
            return document.createTextNode(vnode);

        switch (vnode.type) {
            case 'element':
                return RendererElement.createDomElement(vnode);
            case 'component':
                return RendererComponent.createComponent(vnode);
            case 'dynamic-component':
                return RendererComponent.createDynamicComponent(vnode);
            case 'slot-if':
                return IfCondition.createIfCondition(vnode);
            case 'slot-for':
                return For.createForList(vnode);
            default:
                throw new Error(
                    `[RivoX Runtime] Unknown vnode type: ${vnode.type}`
                );
                break;
        }
    },
}


export const mount = Renderer.mount;