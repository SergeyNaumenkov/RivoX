/* 
    Slot - special item in dom, which create comment-anchor in dom
    Used for: reactivity, for, if and etc
*/

import { } from './index.js'

export const Slot = {
    createSlot() {
        return {
            start: document.createComment("-->--"),
            end: document.createComment("--<--"),
            nodes: [],
            component: null,
            __rivox__slot: true,

            mount(parentNode) {
                parentNode.appendChild(this.start);
                parentNode.appendChild(this.end);
            },

            mountBefore(parentNode, refNode) {
                parentNode.insertBefore(this.start, refNode);
                parentNode.insertBefore(this.end, refNode);
            },

            insert(component) {
                if (Array.isArray(component)) {
                    component.forEach(node => {
                        this.end.parentNode.insertBefore(node, this.end);
                    });

                    return;
                }

                this.end.parentNode.insertBefore(component, this.end);
            },

            replace(component, props) {
                this.clear();

                const res = component().render();
                const dom = this.mount(res);
                this.insert(component);
            },

            clear() {
                let node = this.start.nextSibling;

                while (node !== this.end) {
                    const next = node.nextSibling;
                    node.remove();
                    node = next;
                }

                this.nodes = [];
            }
        }
    }
}

export const createSlot = Slot.createSlot;