

function render() {
	return {
    "tag": "div",
    "props": {},
    "children": [
        {
            "tag": "input",
            "props": {
                "placeholder": "Test placeholder"
            },
            "children": []
        }
    ]
};
}

/* Generate DOM when site is loaded */
const generatedDOM = CreateDOM(render());
document.getElementById('app').appendChild(generatedDOM);
