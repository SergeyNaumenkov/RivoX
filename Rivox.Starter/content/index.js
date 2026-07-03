

function render() {
	return {
    "tag": "div",
    "props": {},
    "children": [
        [
            {
                "tag": "button",
                "props": {
                    "color": "red",
                    "onClick": "Change()",
                    "padding": "10px"
                },
                "children": [
                    {
                        "type": "binding",
                        "key": "buttonText2"
                    }
                ]
            },
            {
                "tag": "p",
                "props": {},
                "children": [
                    {
                        "type": "text",
                        "value": "Counter: "
                    },
                    {
                        "type": "binding",
                        "key": "counter"
                    }
                ]
            }
        ]
    ]
};
}

    const [buttonText2, setButtonText2] = RVX.newState('buttonText2', 'Button text from reactivity');
    function Change()
    {
        setButtonText2("Button text changed from reactivity");
    }

    function GetFromComponent()
    {
        console.log("GetFromComponent");
    }


const [pageTitle, setPageTitle] = RVX.newState('pageTitle', 'Empty title');
const [buttonText, setButtonText] = RVX.newState('buttonText', 'none');
const [counter, setCounter] = RVX.newState('counter', 0);

function ChangePageTitle()
{
    setPageTitle('Hello RivoX!');
}

function ChangeButtonText()
{
    setButtonText('Its button from component!');
}

function IncrementCounter()
{
    setCounter(counter() + 1);
    setButtonText('Its button from component!');
}



/* Generate DOM when site is loaded */
const generatedDOM = CreateDOM(render());
document.getElementById('app').appendChild(generatedDOM);
