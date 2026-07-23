import { h, Rivox } from './modules/Rivox/index.js'
function Header(main) {
    main = { fontSize: '20px', allUsers: ['test'], ...main };

    const menuItems = [
        { title: 'Docs', link: '#' },
        { title: 'About', link: '#' },
        { title: 'Support', link: '#' },
        { title: 'Install', link: '#' },
    ]
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', { class: 'rivox-header-main-container' },
                 Rivox.rvxIfBlock(main.allUsers, (item, index) => [Rivox.rvxForBlock(main.allUsers, (item, index) => [h('p', {}, 'UserName: ', item)])]));
        }
        , onMount() {
        }
    };
}

function render() {
    return [h('div', {}, h('p', {}, 'Its from main'), h('button', { onClick: ShowHide }, 'Press me'), Rivox.rvxForBlock(items, (item, index) => [h('p', { color: item }, 'Text: ', item)]), Rivox.rvxIfBlock(isShow, (item, index) => [h('p', {}, 'Its secomd item!'), h('p', {}, 'Its secomd item!')]), h(Header, { fontSize: '12px', allUsers: ['comma', 'and', 'banned!'] }))];
}

const isShow = Rivox.createState(true);
const items = Rivox.createState(['red', 'blue', 'green', 'brown']);
function ShowHide() {
    isShow.set(!isShow.get());
}

const users = Rivox.createState(['Sergey', 'Igor', 'Uriy']);

/* Generate DOM when site is loaded */
const app = Rivox.mount(render());
document.getElementById('app').appendChild(app);
