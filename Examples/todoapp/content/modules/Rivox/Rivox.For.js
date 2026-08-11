import { Rivox } from './index.js'
import { Slot } from "./Rivox.Slot.js"

import { RendererUtils } from './Rivox.Renderer.Utils.js'

export const For = {
    createForList(vnode) {
        const slot = Slot.createSlot();

        const effect = Rivox.createEffect(() => {
            slot.clear();

            const nodes = vnode.list.map((item, index) =>
                Rivox.mount(vnode.renderItem(item, index))
            );

            if (!slot.isMounted)
                nodes.forEach(node => slot.pendingInsert(node));
            else
                nodes.forEach(node => slot.insert(node));
        });

        slot.effect = effect;

        return slot;
    }
}