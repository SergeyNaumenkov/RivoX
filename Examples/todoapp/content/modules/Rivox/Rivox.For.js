import { Rivox } from './index.js'
import { Slot } from "./Rivox.Slot.js"

import { RendererUtils } from './Rivox.Renderer.Utils.js'

export const For = {
    createForList(vnode) {
        const slot = Slot.createSlot();

        const isReactivity = RendererUtils.isReactivityState(vnode.list);
        const getList = () => {
            if (!isReactivity)
                return vnode.list;

            if (vnode.list.__rvx_state__)
                return vnode.list();

            return vnode.list;
        };

        const buildList = () => {

            const list = getList();

            return getList().map((item, index) =>
                Rivox.mount(
                    vnode.renderItem(item, index)
                ));
        };

        slot.pendingInitial = buildList();

        if (isReactivity) {
            vnode.list.subscribe(() => {
                slot.clear();

                buildList().forEach(node => {
                    slot.insert(node)
                });
            });
        }

        return slot;
    }
}