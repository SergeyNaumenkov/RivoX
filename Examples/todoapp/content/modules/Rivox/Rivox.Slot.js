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
            pendingNodes: [],
            childSlots: [],
            isMounted: false,
            __rivox__slot: true,
            effect: null,

            mount(parentNode) {
                parentNode.appendChild(this.start);
                parentNode.appendChild(this.end);

                this.pendingNodes.forEach(node => {
                    this.insertNode(node);
                });

                this.pendingNodes = [];
                this.isMounted = true;
            },

            mountBefore(parentNode, refNode) {
                parentNode.insertBefore(this.start, refNode);
                parentNode.insertBefore(this.end, refNode);

                this.isMounted = true;

                this.pendingNodes.forEach(node => {
                    this.insertNode(node);
                });

                this.pendingNodes = [];
            },

            pendingInsert(node) {
                this.pendingNodes.push(node);
            },

            insertNode(node) {
                // Если это другой Slot
                if (node?.__rivox__slot) {
                    this.childSlots.push(node);
                    node.mountBefore(this.end.parentNode, this.end);

                    if (node.pendingInitial) {
                        node.insert(node.pendingInitial);
                    }

                    return;
                }

                this.end.parentNode.insertBefore(node, this.end);
            },

            insert(component) {
                if (!this.isMounted) {
                    this.pendingInsert(component);
                    return;
                }

                if (Array.isArray(component)) {
                    component.forEach(node => {
                        this.end.parentNode.insertBefore(node, this.end);
                    });

                    return;
                }

                if (component?.__rivox__slot) {
                    this.childSlots.push(component);

                    component.mountBefore(
                        this.end.parentNode,
                        this.end
                    );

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
                /* if (!this.isMounted)
                    return; */

                this.childSlots.forEach(childSlot => {
                    childSlot.destroy();
                });

                this.childSlots = [];

                if (!this.start.parentNode) {
                    this.nodes = [];
                    this.pendingNodes = [];
                    return;
                }

                const stopEffectsOnNode = (node) => {
                    if (!node || node.nodeType !== Node.ELEMENT_NODE)
                        return;

                    if (Array.isArray(node.__rivox_effects__)) {
                        node.__rivox_effects__.forEach(effect => effect.stop && effect.stop());
                        node.__rivox_effects__ = [];
                    }

                    node.childNodes.forEach(child => stopEffectsOnNode(child));
                };

                let node = this.start.nextSibling;

                while (node && node !== this.end) {
                    const next = node.nextSibling;
                    stopEffectsOnNode(node);
                    node.remove();
                    node = next;
                }

                this.nodes = [];
            },

            destroy() {
                if (this.effect) {
                    this.effect.stop();
                    this.effect = null;
                }

                this.clear();

                this.isMounted = false;
                this.pendingNodes = [];
                this.nodes = [];
            }
        }
    }
}

export const createSlot = Slot.createSlot;