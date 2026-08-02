
export const RendererUtils = {
    isReactivityState(vnode) {
        if (typeof vnode === 'function' && vnode.__rvx_state__)
            return true;

        return false;
    }
}