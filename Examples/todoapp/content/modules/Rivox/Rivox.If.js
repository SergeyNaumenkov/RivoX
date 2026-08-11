import { Rivox } from './index.js'
import { Slot } from "./Rivox.Slot.js"

function resolveConditionValue(condition) {
    if (typeof condition === 'function') {
        return resolveConditionValue(condition());
    }

    if (condition && typeof condition.get === 'function') {
        return condition.get();
    }

    return condition;
}

export const IfCondition = {
    createIfCondition(vnode) {
        const slot = Slot.createSlot();

        const effect = Rivox.createEffect(() => {
            const shouldRenderMain = resolveConditionValue(vnode.condition);

            slot.clear();

            if (!shouldRenderMain && !vnode.elseRender)
                return;

            const children = shouldRenderMain
                ? vnode.render()
                : vnode.elseRender();

            children.forEach(childVnode => {
                const node = Rivox.mount(childVnode);

                if (slot.isMounted)
                    slot.insert(node);
                else
                    slot.pendingInsert(node);
            });
        });

        slot.effect = effect;

        return slot;
    }
}