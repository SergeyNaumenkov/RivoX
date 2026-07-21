import { h, Rivox } from './modules/Rivox/index.js'



function render() {
    return h('div', {}, h('p', {}, 'Its from main'), h('button', { onClick: ShowHide }, 'Press me'),
        Rivox.rvxForBlock(items, (item, index) => [h('p', { color: item }, 'Text: ', item)]),
        Rivox.rvxIfBlock(isShow, () => [h('p', {}, 'Its secomd item!'), h('p', {}, 'Its secomd item!')]))
}

const isShow = Rivox.createState(true);
const items = Rivox.createState(['red', 'blue', 'green', 'brown']);
function ShowHide() {
    isShow.set(!isShow.get());
}

/* Generate DOM when site is loaded */
const app = Rivox.mount(render());
document.getElementById('app').appendChild(app);
