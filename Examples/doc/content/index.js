import { h, Rivox } from './modules/Rivox/index.js'
function SideBar(props) {
    props = { test: 'testStringProps', ...props };

    const introList = [
        { title: 'Introduction', link: '#Introduction', onClick: "ChangeComponent(0)" },
        { title: 'Getting Started', link: '#GettingStarted', onClick: "ChangeComponent(1)" },
        { title: 'Installation', link: '#PlatformInstallation', onClick: "ChangeComponent(2)" },
    ];

    const basicsList = [
        { title: 'View Syntax', link: '#ViewSyntax' },
        { title: 'Reactivity Basics', link: '#Reactivity' },
        { title: 'Conditional Rendering', link: '#ConditionalRendering' },
        { title: 'List Rendering', link: '#ListRendering' },
    ];


    const componentsList = [
        { title: 'Component Basics', link: '#ComponentBasic' },
        { title: 'Props', link: '#ComponentProps' },
        { title: 'Static/Dynamic components', link: '#StaticDynamicComponents' },
    ];

    const styleList = [
        { title: 'Scoped Styles', link: '#ScopedStyles' },
        { title: 'Global Styles', link: '#GlobalStyles' },
    ];
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', { class: 'rivox-docs-sidebar' }, h('p', { class: 'rivox-docs-sidebar-title-list top-20' }, 'Introduction'), Rivox.rvxForBlock(introList, (item, index) => [h('a', { class: 'rivox-docs-sidebar-item-list' }, item.title)]), h('p', { class: 'rivox-docs-sidebar-title-list top-20' }, 'Basics'), Rivox.rvxForBlock(basicsList, (item, index) => [h('a', { class: 'rivox-docs-sidebar-item-list' }, item.title)]), h('p', { class: 'rivox-docs-sidebar-title-list top-20' }, 'Components'), Rivox.rvxForBlock(componentsList, (item, index) => [h('a', { class: 'rivox-docs-sidebar-item-list' }, item.title)]), h('p', { class: 'rivox-docs-sidebar-title-list top-20' }, 'Styles'), Rivox.rvxForBlock(styleList, (item, index) => [h('a', { class: 'rivox-docs-sidebar-item-list' }, item.title)]));
        }
        , onMount() {
        }
    };
}
function Header() {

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
            return h('div', { class: 'rivox-header-main-container' }, h('div', { class: 'rivox-header-content-container' }, h('p', { class: 'rivox-header-logo-text' }, 'Rivo', h('span', { fontSize: '30px', color: '#ff4d4f' }, 'X')), h('div', { class: 'rivox-items-container' }, Rivox.rvxForBlock(menuItems, (item, index) => [h('p', { class: 'rivox-header-item' }, item.title)]))));
        }
        , onMount() {
        }
    };
}

function render() {
    return [h('div', {}, h('p', {}, 'Its from main'), h('button', { onClick: ShowHide }, 'Press me'), Rivox.rvxForBlock(items, (item, index) => [h('p', { color: item }, 'Text: ', item)]), Rivox.rvxIfBlock(isShow, (item, index) => [h('p', {}, 'Its secomd item!'), h('p', {}, 'Its secomd item!')]), h(Header, {}), h(SideBar, {}))];
}

const isShow = Rivox.createState(true);
const items = Rivox.createState(['red', 'blue', 'green', 'brown']);
function ShowHide() {
    isShow.set(!isShow.get());
}

/* Generate DOM when site is loaded */
const app = Rivox.mount(render());
document.getElementById('app').appendChild(app);
