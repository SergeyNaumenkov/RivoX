

function SideBar(props) {
    const DP = {
        color: 'red',
        fontSize: '25px',
        text: 'empty text',
        ...props
    };

    return h('div', {}, h('p', { color: DP.color, fontSize: DP.fontSize }, DP.text))
}
function Test(props) {
    return h('div', {}, h('p', {}, 'Second Component!'))
}

function SetTestSideBar(sideProps) {
    let name = 'Sergey';

    return h('p', { color: sideProps.color, fontSize: sideProps.fontSize }, sideProps.componentText + name)
}

function render() {
    return h('div', {}, h('p', { class: 'rivox-text' }, 'RivoX'),
        SideBar({ color: 'red', text: 'hello world, !' }))
}

/* Generate DOM when site is loaded */
const generatedDOM = RVX_Gen.CreateDom(render());
document.getElementById('app').appendChild(generatedDOM);
