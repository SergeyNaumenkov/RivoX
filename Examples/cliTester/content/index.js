import { h, Rivox } from './modules/Rivox/index.js'

function render() {
return [h('div',{},h('p',{color: 'green'},'Hello, World!'))];
}

/* Generate DOM when site is loaded */
const app = Rivox.mount(render());
document.getElementById('app').appendChild(app);
