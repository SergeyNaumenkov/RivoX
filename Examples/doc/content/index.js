

function SideBar(props) {
	return h('div',{},h('p',{color: props.color,fontSize: props.fntSize},props.text))
}
function Test(props) {
	return h('div',{},h('p',{},'Second Component!'))
}

function render() {
	return h('div',{},h('p',{color: reactivityText},reactivityText),h('button',{onClick: 'Test()'},'Press me!'),SideBar({text: stringTest,color: 'red',fntSize: '30px'}))
}

    const reactivityText = Rivox.createState('SideBar');

    function Test()
    {
        if(reactivityText.get() === 'SideBar')
            reactivityText.set("Test");
        else
            reactivityText.set("SideBar");
    }

    const stringTest = "Hello from variable!";
    const isShow = true;

    const items = ['red', 'green', 'black', 'blue'];

/* Generate DOM when site is loaded */
const generatedDOM = RVX_Gen.CreateDom(render());
document.getElementById('app').appendChild(generatedDOM);
