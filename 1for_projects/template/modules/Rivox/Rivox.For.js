import { Rivox } from './index.js'
import { Slot } from "./Rivox.Slot.js"

import { RendererUtils } from './Rivox.Renderer.Utils.js'

export const For = {
    createForList(vnode) {
        const slot = Slot.createSlot();
        let isFirstRun = true;

        Rivox.createEffect(() => {
            if (!isFirstRun)
                slot.clear();

            isFirstRun = false;

            const nodes = vnode.list.map((item, index) =>
                Rivox.mount(vnode.renderItem(item, index))
            );

            nodes.forEach(node => slot.insert(node));
        });

        return slot;
    }
}