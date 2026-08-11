/* 

*/

/* 
    Helper function for insert if in vnode
*/
export function IfBlock(condition, render, elseRender = null) {
    return {
        type: 'slot-if',
        condition,
        render,
        elseRender
    }
}

/* 
    Helper function for insert for in vnode
*/
export function ForBlock(list, renderItem) {
    return {
        type: 'slot-for',
        list,
        renderItem
    }
}