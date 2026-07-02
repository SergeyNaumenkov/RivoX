function render() {
    return {
        "tag": "div",
        "props": {
            "padding": "20px"
        },
        "children": [
            {
                "tag": "p",
                "props": {
                    "fontSize": "20px",
                    "color": "blue"
                },
                "children": [
                    {
                        "type": "text",
                        "value": "Title: "
                    },
                    {
                        "type": "binding",
                        "key": "title"
                    }
                ]
            },
            {
                "tag": "button",
                "props": {
                    "onclick": "toggle()"
                },
                "children": [
                    {
                        "type": "text",
                        "value": "Toggle list"
                    }
                ]
            },
            {
                "type": "if",
                "condition": "isShow",
                "children": [
                    {
                        "type": "for",
                        "item": "item",
                        "list": "items",
                        "children": [
                            {
                                "tag": "p",
                                "props": {
                                    "fontSize": "16px"
                                },
                                "children": [
                                    {
                                        "type": "binding",
                                        "key": "item"
                                    }
                                ]
                            }
                        ]
                    }
                ]
            }
        ]
    };
}

const [title, setTitle] = RVX.newState('title', 'Hello RivoX');
const [isShow, setIsShow] = RVX.newState('isShow', true);
const [items, setItems] = RVX.newState('items', ['One', 'Two', 'Three']);

function toggle() {
    setIsShow(!isShow());
}




/* Generate DOM when site is loaded */
const generatedDOM = CreateDOM(render());
document.getElementById('app').appendChild(generatedDOM);