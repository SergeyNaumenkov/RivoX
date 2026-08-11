import { ForBlock, IfBlock } from './Rivox.codegen.Helpers.js';
import { h } from './Rivox.Dom.js';
import { newArray, newObject, newString, newNumber, createMany, createEffect, newBoolean } from './Rivox.Reactivity.js';
import { createSlot } from './Rivox.Slot.js';
import { mount } from './Rivox.Renderer.js';

/* 
    Export with 'Rivox' namespace
    .. For service code ..
*/
export const Rivox = {
    // macros for vnode defs
    h: h,

    newArray: newArray,

    newObject: newObject,

    newString: newString,

    newNumber: newNumber,

    newBoolean: newBoolean,

    ref: {
        createMany: createMany,
    },


    // Create slot
    createSlot: createSlot,

    // mount vdom into dom
    mount: mount,

    createEffect: createEffect,

    // insert if block
    rvxIfBlock: IfBlock,

    // insert for block
    rvxForBlock: ForBlock
};

/* 
    Export without 'Rivox' namespace.
*/
export {
    // macros for vnode defs
    h,

    newArray,

    newObject,

    newString,

    newNumber,

    newBoolean
}