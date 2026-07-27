import { Rivox } from './index.js'
import { Slot } from "./Rivox.Slot.js"

export const IfCondition = {
    createIfCondition(vnode) {
        console.log('vnode: ', vnode.condition());
        const slot = Slot.createSlot();

        const buildContent = () => {
            if (vnode.condition()) {
                return Rivox.mount(vnode.render());
            }

            return null;
        };

        slot.pendingInitial = buildContent();

        vnode.condition.subscribe(() => {
            slot.clear();
            const node = buildContent();
            if (node)
                slot.insert(node);
        });

        return slot;
    }
}