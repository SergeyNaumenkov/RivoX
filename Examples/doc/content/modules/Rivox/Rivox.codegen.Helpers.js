/* 

*/

/* 
    Helper function for insert if in vnode
*/
export function IfBlock(condition, render) {
    return {
        type: 'slot-if',
        condition,
        render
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