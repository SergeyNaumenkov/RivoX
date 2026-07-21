import { Rivox } from './index.js'
import { Slot } from "./Rivox.Slot.js"

export const IfCondition = {
    createIfCondition(vnode) {
        const slot = Slot.createSlot();

        const buildContent = () => {
            if (vnode.condition.get()) {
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