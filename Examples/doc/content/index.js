import { h, Rivox } from './modules/Rivox/index.js'
function TocTemplate() {
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', {}, Rivox.rvxForBlock([1, 2], (item, index) => [h('p', {}, item)]), h('p', { color: 'red', fontSize: '44px', backgroundColor: 'blue' }, 'static text: ', 'Its static text!'));
        }
        , onMount() {
        }
    };
}

function render() {
    return [h('div', {}, h(TocTemplate, {}), h('div', { class: 'rivox-app-content-container' }, h('aside', { class: 'rivox-sidebar' }), h('main', { class: 'rivox-docs-main' }), h('aside', { class: 'rivox-props' })))];
}

//const currentComponent = Rivox.createState(WhatIsRVX);
//const tocCurrentData = Rivox.createState(['test2']);

/* Generate DOM when site is loaded */
const app = Rivox.mount(render());
document.getElementById('app').appendChild(app);
