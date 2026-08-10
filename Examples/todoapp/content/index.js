import { h, Rivox } from './modules/Rivox/index.js'

function render() {
    return [h('div', {}, h('p', { color: 'green' }, () => testString, 'And user name: ', () => user.name), Rivox.rvxForBlock(items, (item, index) => [h('p', {}, 'item: ', () => item)]), h('button', { onClick: Change }, 'Press me'))];
}

const testString = Rivox.newString('Hello!');
const user = Rivox.newObject({ name: 'Sergey' });

function Change() {
    testString.set('New String Value!');
    user.name = 'Banned!';
    items.replaceAt(1, 'test2-replaced');
}

const items = Rivox.newArray(['test', 'test2', 'test3']);

/* Generate DOM when site is loaded */
const app = Rivox.mount(render());
document.getElementById('app').appendChild(app);
