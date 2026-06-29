

function render() {
    return {
        tag: "div",
        props: { minHeight: "100vh", backgroundColor: "#1a1a2e", padding: "0" },
        children: [
            {
                tag: "div",
                props: { backgroundColor: "#16213e", padding: "20px", boxShadow: "0 2px 10px rgba(0,0,0,0.3)" },
                children: [
                    {
                        tag: "p",
                        props: { fontSize: "28px", fontWeight: "bold", color: "#e94560", margin: "0" },
                        children: [
                            { type: "text", value: "RivoX Framework" },
                        ]
                    },
                    {
                        tag: "button",
                        props: { color: "white", backgroundColor: "#e94560", onclick: "toggleMenu()", cursor: "pointer", border: "none", padding: "10px 20px", borderRadius: "8px", fontSize: "16px" },
                        children: [
                            { type: "text", value: "Toggle Menu" },
                        ]
                    },
                ]
            },
            {
                type: "if",
                condition: "isShowMenu",
                children: [
                    {
                        tag: "div",
                        props: { backgroundColor: "#0f3460", padding: "20px", margin: "20px", borderRadius: "12px" },
                        children: [
                            {
                                tag: "p",
                                props: { fontSize: "20px", color: "#e94560", marginBottom: "10px" },
                                children: [
                                    { type: "text", value: "Navigation" },
                                ]
                            },
                            {
                                type: "for",
                                item: "item",
                                list: "menuItems",
                                children: [
                                    {
                                        tag: "p",
                                        props: { fontSize: "16px", backgroundColor: "#16213e", color: "white", padding: "10px", borderRadius: "8px", marginBottom: "8px", cursor: "pointer" },
                                        children: [
                                            { type: "binding", key: "item" },
                                        ]
                                    },
                                ]
                            },
                        ]
                    },
                ]
            },
            {
                tag: "div",
                props: { padding: "40px" },
                children: [
                    {
                        tag: "p",
                        props: { fontSize: "36px", color: "white", textAlign: "center" },
                        children: [
                            { type: "binding", key: "pageTitle" },
                        ]
                    },
                    {
                        tag: "p",
                        props: { fontSize: "16px", color: "#a8a8b3", textAlign: "center", marginTop: "10px" },
                        children: [
                            { type: "text", value: "A compiled frontend framework without Virtual DOM" },
                        ]
                    },
                ]
            },
        ]
    }
}

const [pageTitle, setPageTitle] = RVX.newState('pageTitle', 'Welcome to RivoX');
const [isShowMenu, setIsShowMenu] = RVX.newState('isShowMenu', false);
const [menuItems, setMenuItems] = RVX.newState('menuItems', ['Home', 'About', 'Contact']);

function toggleMenu() {
    setIsShowMenu(!isShowMenu());
}



/* Generate DOM when site is loaded */
const generatedDOM = CreateDOM(render());
document.getElementById('app').appendChild(generatedDOM);