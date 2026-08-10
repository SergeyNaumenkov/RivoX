
export const RendererUtils = {
    isReactivityState(vnode) {
        if (
            typeof vnode === 'function' ||
            (Array.isArray(vnode) && vnode.__rvx_array__) ||
            vnode.__rvx_flat_type_data__ || vnode.__rvx_object__
        ) {
            return true;
        }

        return false;
    }
}