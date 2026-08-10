import { h, Rivox } from './modules/Rivox/index.js'

function render() {
    return [h('div', { class: 'rivox-sub-app-container' },
        h('div', { class: 'rivox-app-header-container' },
            h('p', { class: 'rivox-app-title-text' }, 'Todo App')),
        h('div', { class: 'rivox-app-bottom-header-text-container' },
            h('p', { class: 'rivox-app-subtitle-text' }, 'A simple todo app built with Rivox'),
            h('p', { class: 'rivox-app-subtitle-text' }, () => numberRvx, ' tasks remaining')),
        h('div', { class: 'rivox-app-content-container' },
            h('div', { class: 'rivox-todo-input-container' },
                h('input', { value: stringRvx, oninput: (e) => changedInputText(e), id: 'rivox-input-id', class: 'rivox-input', placeholder: 'What needs to be done?' }),
                h('button', { class: 'rivox-input-add-button', onClick: AddTask }, 'Add')),
            h('div', { class: 'rivox-app-button-group' },
                h('button', { onClick: RemoveTask, class: 'rivox-app-button rvx-button-active' }, 'All'),
                h('button', { class: 'rivox-app-button' }, 'Active'),
                h('button', { class: 'rivox-app-button' }, 'Completed')),
            h('div', { class: 'rivox-active-tasks-container' },
                Rivox.rvxForBlock(arr, (item, index) => [
                    h('div', { class: 'rivox-list-container' },
                        h('label', { class: 'rivox-checkbox' },
                            h('input', { type: 'checkbox' }),
                            h('span', { class: 'rivox-checkbox-box' }),
                            h('span', { class: 'rivox-checkbox-label' })),
                        h('p', { class: 'rivox-list-item' }, item))]),),
            h('div', { class: 'rivox-list-information-container' },
                h('p', { class: 'rivox-app-subtitle-text' }, 'test: ', () => stringRvx),
                h('p', { class: 'rivox-app-subtitle-text' }, 'Person Name: ', () => objRvx.name),
                h('p', { class: 'rivox-app-subtitle-text' }, () => numberRvx, ' task remaining'))))];
}

/* const arr = Rivox.newArray([]);
const stringRvx = Rivox.newString();
const numberRvx = Rivox.newNumber(); */

const [numberRvx, stringRvx, arr, objRvx] = Rivox.ref.createMany(0, 'Test', [], { name: 'John', age: 30, city: 'New York' });

function AddTask() {
    arr.push(stringRvx.get());
    stringRvx.set('');
    numberRvx.set(arr.length);

    // Test
    objRvx.name = 'Sergey';
}

function changedInputText(event) {
    stringRvx.set(event.target.value);
}

function RemoveTask() {
    arr.clear();
    numberRvx.set(arr.length);
}

/* Generate DOM when site is loaded */
const app = Rivox.mount(render());
document.getElementById('app').appendChild(app);
