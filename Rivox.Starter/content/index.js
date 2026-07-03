

function render() {
	return {
    "tag": "div",
    "props": {},
    "children": [
        {
            "tag": "button",
            "props": {
                "class": "button-main-style",
                "onClick": "ChangePageTitle()"
            },
            "children": [
                {
                    "type": "text",
                    "value": "Press me"
                }
            ]
        },
        {
            "tag": "button",
            "props": {
                "onClick": "Test()"
            },
            "children": [
                {
                    "type": "text",
                    "value": "Test"
                }
            ]
        },
        [
            {
                "tag": "button",
                "props": {
                    "class": "second-button",
                    "onClick": "IncrementCounter()"
                },
                "children": [
                    {
                        "type": "binding",
                        "key": "buttonText"
                    }
                ]
            },
            {
                "tag": "p",
                "props": {},
                "children": [
                    {
                        "type": "text",
                        "value": "count: "
                    },
                    {
                        "type": "binding",
                        "key": "counter"
                    }
                ]
            }
        ],
        {
            "tag": "p",
            "props": {
                "class": "text-page-title"
            },
            "children": [
                {
                    "type": "text",
                    "value": "Title of the page: "
                },
                {
                    "type": "binding",
                    "key": "pageTitle"
                }
            ]
        }
    ]
};
}

    function Test()
    {
        console.log("Test");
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
