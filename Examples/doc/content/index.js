function SideBar(props = {}) {
    return h('div', {}, h('p', {}, props.text))
}

function Test(props = {}) {
    return h('div', {},
        h('button', props, props.text)
    )
}

function render() {
    return h('div', {},
        h('button', { onClick: 'Start()' }, "Press me"),
        h('p', {}, "text"),
        Rivox.mountDynamicComponent(component)
    )
}

const component = Rivox.componentRef(SideBar, { text: 'Hello' });
function Start() {
    if (component.get() === Test)
        component.Change(SideBar, { text: 'Hello' });
    else
        component.Change(Test,
            {
                onClick: 'Start()',
                text: 'new text here!',
                color: 'red',
                padding: '5px',
                fontSize: '20px',
                margin: '20px',
                width: '200px'
            }
        );
}

/* Generate DOM when site is loaded */
const generatedDOM = RVX_Gen.CreateDom(render());
document.getElementById('app').appendChild(generatedDOM);
