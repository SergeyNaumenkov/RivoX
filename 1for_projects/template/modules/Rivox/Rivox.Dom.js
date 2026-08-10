import { RendererUtils } from "./Rivox.Renderer.Utils.js";

/* 
    Function for def a new VNode element
*/
export function h(tag, props, ...children) {

    // Component
    if (RendererUtils.isReactivityState(tag)) {
        return {
            type: 'dynamic-component',
            component: tag,
            props: props || {}
        }
    }
    else if (typeof tag === "function") {
        return {
            type: "component",
            component: tag,
            props: props || {}
        };
    }

    // element
    return {
        type: "element",
        tag,
        props: props || {},
        children: children.flat(child => {
            if(RenedererUtils.isReactivityState(child)) {
                return [child];
            }

            return child;
        })
    };
}