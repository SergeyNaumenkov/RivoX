import { h, Rivox } from './modules/Rivox/index.js'
function Header(main) {
    main = { fontSize: '20px', allUsers: ['Sergey', 'Oleg', 'Igor'], ...main };

    const menuItems = [
        { title: 'Docs', link: '#' },
        { title: 'About', link: '#' },
        { title: 'Support', link: '#' },
        { title: 'Install', link: '#' },
    ]

    function Test() {
        main.allUsers.set(['not banned!']);
    }

    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', { class: 'rivox-header-main-container' },
                h('button', { onClick: Test }, "Change"),
                Rivox.rvxForBlock(main.allUsers, (item, index) => [h('p', {}, 'UserName: ', item)]));
        }
        , onMount() {
        }
    };
}

function render() {
    return [h('div', {}, h('p', {}, 'Its from main'), h('button', { onClick: ShowHide }, 'Press me'), Rivox.rvxForBlock(items, (item, index) => [h('p', { color: item }, 'Text: ', item)]), Rivox.rvxIfBlock(isShow, (item, index) => [h('p', {}, 'Its secomd item!'), h('p', {}, 'Its secomd item!')]),
        h(Header, { fontSize: '12px', allUsers: users }))];
}

const isShow = Rivox.createState(true);
const items = Rivox.createState(['red', 'blue', 'green', 'brown']);
const users = Rivox.createState(['Sergey', 'Igor', 'Uriy']);
function ShowHide() {
    isShow.set(!isShow.get());

    users.set(['banned!']);
}


/* Generate DOM when site is loaded */
const app = Rivox.mount(render());
document.getElementById('app').appendChild(app);
