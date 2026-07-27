import { h, Rivox } from './modules/Rivox/index.js'
function RivoxHeader() {
return {type: 'component',setup() {
}
,render() {
return h('header',{class: 'rivox-header-main-container'},h('div',{class: 'rivox-header-sub-container'},h('div',{class: 'rivox-header-left-block'},h('p',{class: 'rivox-header-logo-text',title: 'Go to homepage'},'RivoX'),Rivox.rvxForBlock([{title: 'General', link: ''},{title: 'Docs', link: ''},{title: 'About', link: ''}],(item,index) => [h('a',{href: item.link,class: 'rivox-header-link'},item.title)])),h('div',{class: 'rivox-header-right-block'},h('input',{placeholder: 'Search documentation',class: 'rivox-header-input-search'}),h('button',{href: '',class: 'rivox-header-button-link'},'GitHub'))));
}
,onMount() {
}
};
}
function TableOfContent(main) {
main = {tocContent: [],...main};
return {type: 'component',setup() {
}
,render() {
return h('div',{},h('p',{color: 'white'},'On This Page:'),h('div',{class: 'rivox-mt-30'},Rivox.rvxForBlock(main.tocContent,(item,index) => [h('ul',{class: 'rivox-toc-list-item'},h('li',{},item))])));
}
,onMount() {
}
};
}
function RivoxSideBar() {

        function ChangePage(page)
        {
            currentPage.set(page);
            console.log('page: ',page.toc);
            currentTocContet.set(page.toc);
        }
    return {type: 'component',setup() {
}
,render() {
return h('div',{class: 'rivox-sidebar-main-container'},h('div',{class: 'rivox-sidebar-section-container'},h('p',{class: 'rivox-sidebar-title rivox-mb-10'},'Introduction'),Rivox.rvxForBlock([{title: 'What is RivoX?', link: Test},{title: 'Why RivoX?', link: WhyRivox},{title: 'Architecture overview', link: Architecture}],(item,index) => [h('p',{onClick: () => ChangePage(item.link),class: 'rivox-sidebar-section-item'},item.title)])),h('div',{class: 'rivox-sidebar-section-container rivox-mt-20'},h('p',{class: 'rivox-sidebar-title rivox-mb-10'},'Getting Started'),Rivox.rvxForBlock([{title: 'Installation', link: ''},{title: 'Create your first project', link: ''},{title: 'Project structure', link: ''},{title: 'Build & Run', link: ''}],(item,index) => [h('a',{href: item.link,class: 'rivox-sidebar-section-item'},item.title)])),h('div',{class: 'rivox-sidebar-section-container rivox-mt-20'},h('p',{class: 'rivox-sidebar-title rivox-mb-10'},'RivoX Basics'),Rivox.rvxForBlock([{title: 'Views', link: ''},{title: 'Element', link: ''},{title: 'Attribute', link: ''},{title: 'Style', link: ''},{title: 'Event', link: ''}],(item,index) => [h('a',{href: item.link,class: 'rivox-sidebar-section-item'},item.title)])),h('div',{class: 'rivox-sidebar-section-container rivox-mt-20'},h('p',{class: 'rivox-sidebar-title rivox-mb-10'},'Components'),Rivox.rvxForBlock([{title: 'Declare component', link: ''},{title: 'Component props', link: ''},{title: 'Component scope', link: ''},{title: 'Static constants', link: ''},{title: 'Component composition', link: ''}],(item,index) => [h('a',{href: item.link,class: 'rivox-sidebar-section-item'},item.title)])),h('div',{class: 'rivox-sidebar-section-container rivox-mt-20'},h('p',{class: 'rivox-sidebar-title rivox-mb-10'},'Control Flow'),Rivox.rvxForBlock([{title: 'Conditional rendering', link: ''},{title: 'Loops', link: ''}],(item,index) => [h('a',{href: item.link,class: 'rivox-sidebar-section-item'},item.title)])),h('div',{class: 'rivox-sidebar-section-container rivox-mt-20'},h('p',{class: 'rivox-sidebar-title rivox-mb-10'},'Built-in Features'),Rivox.rvxForBlock([{title: 'import', link: ''},{title: 'Static', link: ''},{title: 'Assets', link: ''}],(item,index) => [h('a',{href: item.link,class: 'rivox-sidebar-section-item'},item.title)])),h('div',{class: 'rivox-sidebar-section-container rivox-mt-20'},h('p',{class: 'rivox-sidebar-title rivox-mb-10'},'Advanced'),Rivox.rvxForBlock([{title: 'Compiler', link: ''},{title: 'AST', link: ''},{title: 'Code Generation', link: ''},{title: 'Plugins', link: ''},{title: 'Custom extension', link: ''}],(item,index) => [h('a',{href: item.link,class: 'rivox-sidebar-section-item'},item.title)])),h('div',{class: 'rivox-sidebar-section-container rivox-mt-20'},h('p',{class: 'rivox-sidebar-title rivox-mb-10'},'Reference'),Rivox.rvxForBlock([{title: 'DSL Syntax', link: ''},{title: 'Error Codes', link: ''},{title: 'API', link: ''}],(item,index) => [h('a',{href: item.link,class: 'rivox-sidebar-section-item'},item.title)])),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Powered by RivoX framework'));
}
,onMount() {
}
};
}
function WhyRivox() {
return {type: 'component',setup() {
}
,render() {
return h('div',{},h('p',{class: 'rivox-content-navigation'},'RivoX > Documentation > Introduction > ',h('span',{class: 'rivox-content-navigation-active'},'Why Rivox?')),h('p',{class: 'rivox-main-title-of-page',id: 'What_is_RivoX'},'Why RivoX?'),h('p',{class: 'rivox-main-content-updated-date'},'Last update: 26 Jule, 2026'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'This page will tell you why and why RivoX was created.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: '___'},'Different approach to development'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'RivoX does not position itself as a killer of other framworks,                 but exists in order to allocate its own for projects where                  it is possible to use a single language, using three different                  ecosystems for this purpose.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: '___'},'Built around compilation'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Almost all popular and modern frameworks use interpretation for their system,                which does most of its work in the browser,                but RivoX has taken a different path and compiles most of it on the server side rather                 than the clients browser. This approach allows:'),Rivox.rvxForBlock(['A optimize generated code','A validate component structure','A detect common mistake before the application runs','A generate lightweight JavaScript'],(item,index) => [h('ul',{class: 'rivox-list'},h('li',{class: 'rivox-list-item'},item))]),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: '___'},'Without Virtual DOM'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Many frameworks are based on Virtual DOM,                which requires you to create a new virtual tree after each change,                 compare it with the old virtual tree, and if you find a change in the tree,                apply it. For small sites, this approach is cheap,                but if the site is large in terms of the amount of content,                then there may be different consequences.'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Initially, RivoX followed the same path of dynamic content updates,                 but later the system was modified.'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'However, since RivoX is compilable, a different principle of reactive data update was chosen for it.                When compiling the DSL source code, the compiler can see where the reactive variable is used                and where the static variable is used.                ',h('br',{}),'For reactive variables, the compiler generates a call into the runtime,                which registers a subscription and remembers exactly which DOM node depends on that variable.                ',h('br',{}),'When the site changes this variable, the runtime does not go through the entire tree,                 it just looks up the node that was saved in the subscription and simply redraws it.                ',h('br',{}),'This approach allows you to get rid of the heavy calculation of two virtual trees.'),h('div',{class: 'rivox-block-section-container'},h('div',{class: 'rivox-block-section-header'},h('p',{class: 'rivox-block-section-title'},'Comparing the two approaches')),h('hr',{class: 'rivox-block-section-divider'}),h('div',{class: 'rivox-block-section-content'},h('div',{class: 'rivox-block-section-left'},h('p',{},'Compiled(RivoX)'),h('div',{class: 'rivox-flow'},h('p',{class: 'rivox-step'},'RivoX Source'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'Compiler'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'Register subscribe'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'State Change'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step step-done'},'Point-update in DOM'))),h('div',{class: 'rivox-block-section-right'},h('p',{},'Interpreted(VDOM)'),h('div',{class: 'rivox-flow'},h('p',{class: 'rivox-step'},'Source '),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'Interpreter '),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'Create Virtual Tree'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'State Change'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'Render Virtual DOM'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'Diff'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step step-done'},'Patch DOM'))))),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: '___'},'Compile-time diagnostics'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Since RivoX is a compiled language,                 it runs an analyzer at the compilation stage,                 which performs diagnostics of the original ',h('span',{class: 'rivox-keywork-highlighter'},'.rvx'),' file.                 This allows the compiler to report detailed diagnostics and stop compilation before invalid JavaScript is generated.'),h('div',{class: 'rivox-block-section-container'},h('div',{class: 'rivox-block-section-header'},h('p',{class: 'rivox-block-section-title'},'Terminal: RivoX build')),h('hr',{class: 'rivox-block-section-divider'}),h('div',{class: 'rivox-block-section-content',gap: '0px'},h('span',{class: 'rivox-code-template-starter'},'> '),h('span',{class: 'rivox-code-template-error'},'[RVX100]'),h('span',{class: 'rivox-code-template-white'},'index.rvx(196,17):'),h('span',{class: 'rivox-code-template-warning'},'Expected'),h('span',{class: 'rivox-code-template-ltBlue'},'{'),h('span',{class: 'rivox-code-template-white'},'but got'),h('span',{class: 'rivox-code-template-error'},'}'))),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'See the Error Codes Reference for a complete list of compiler diagnostics: ',h('span',{class: 'rivox-link-code'},' Reference/Error Codes')),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: '___'},'Our Approach'),h('div',{class: 'quote-block rivox-mt-30'},h('p',{class: 'quote-block-title'},'Our Approach'),h('div',{class: 'quote-block-main-content'},h('p',{class: 'quote-block-text'},'Compile ',h('span',{class: 'quote-block-text-mark'},'more.')),h('p',{class: 'quote-block-text'},'Execute ',h('span',{class: 'quote-block-text-mark'},'less.'))),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'RivoX shifts as much work as possible to compile time,                    allowing the runtime to focus only on creating and updating the DOM.')));
}
,onMount() {
}
};
}
WhyRivox.toc = ['Why Rivox?','Different approach to developmen','Built around compilation','Without Virtual DOM','Compile-time diagnostics','Our Approach'];
function Test() {

        function highlightRvx(code = "@view") 
        {
            const rules = [
                { type: 'keyword', regex: /\b(component|static|import|from|view|script|props|for|if)\b/}
            ];

            let result = '';
            let remaining = code;

            while (remaining.length > 0) {
                let matched = false;
                for (const rule of rules) {
                    const match = remaining.match(new RegExp('^' + rule.regex.source));
                    if (match) {
                        result += `<span class="tok-${rule.type}">${escapeHtml(match[0])}</span>`;
                        remaining = remaining.slice(match[0].length);
                        matched = true;
                        break;
                    }
                }
                if (!matched) {
                    result += escapeHtml(remaining[0]);
                    remaining = remaining.slice(1);
                }
            }
            return result;
        }

        function escapeHtml(str) {
            return str.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
        }
    return {type: 'component',setup() {
}
,render() {
return h('div',{},h('p',{class: 'rivox-content-navigation'},'RivoX > Documentation > Introduction > ',h('span',{class: 'rivox-content-navigation-active'},'What is RivoX?')),h('p',{class: 'rivox-main-title-of-page',id: 'What_is_RivoX'},'What is Rivox?'),h('p',{class: 'rivox-main-content-updated-date'},'Last update: 26 Jule, 2026'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Welcome to the RivoX documentation!'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'This documentation will help you                 understand what Rivox was created                 for and how it works from the inside.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'RivoX is a compiled,                 full stack framework for creating user interfaces                and backends in its own language.                ',h('br',{}),'Instead of running all the code through the interpreter,                 RivoX compiles the code that is in ',h('span',{class: 'rivox-keywork-highlighter'},'.rvx'),' files,                 creating optimized JavaScript output.',h('br',{}),h('span',{fontWeight: 'bold'},'RivoX does not use Virtual DOM diffing.')),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Quick Example'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'RivoX Everywhere'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'RivoX is designed to create both single-page websites(SPA) and backend websites.                 ',h('br',{}),'RivoX allows you to implement your backend,                 bypassing the one that comes out of the box,                 thereby giving you full control over the management of the internal part of the site.                ',h('br',{}),'RivoX can be used as:'),Rivox.rvxForBlock(['A component framework for Single Page Application sites or large sites','A full single page application','A full-stack application, using RivoXs built-in backend runtime','A full-stack application, using your onw backend'],(item,index) => [h('ul',{class: 'rivox-list'},h('li',{class: 'rivox-list-item'},item))]),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'OneFileOneComponent'},'One File - One Component'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'RivoX does not follow the path of other frameworks.                 all component content is defined in one file, markup, logic, variables,                 but RivoX will never limit you in this,                 there are times when the file becomes too large,                 and in order to communicate the readability of the source file,                 it needs to be divided, for this, a snippet system will be added to RivoX,                 which allows you to put any parts into separate ones. files to reuse or embed later.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'OneFileOneComponent'},'Knowledge'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'For a comfortable understanding of how RivoX works, you will need to know the basics:'),Rivox.rvxForBlock(['HTML','CSS','JavaScript'],(item,index) => [h('ul',{class: 'rivox-list'},h('li',{class: 'rivox-list-item'},item))]));
}
,onMount() {
}
};
}
Test.toc = ['What Is RivoX?','RivoX Everywhere','One File - One Component','Knowledge'];
function Architecture() {
return {type: 'component',setup() {
}
,render() {
return h('div',{},h('p',{class: 'rivox-content-navigation'},'RivoX > Documentation > Introduction > ',h('span',{class: 'rivox-content-navigation-active'},'Architecture')),h('p',{class: 'rivox-main-title-of-page',id: 'What_is_RivoX'},'RivoX Architecture'),h('p',{class: 'rivox-main-content-updated-date'},'Last update: 26 Jule, 2026'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'The RivoX architecture was designed so that at the compilation stage everything                was compiled as much as possible, and everything that does not require                compilation got into the runtime.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Compiler'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'RivoX is a compiled language that allows you to compile the ',h('span',{class: 'rivox-keywork-highlighter'},'.rvx'),' source file                and create optimized JavaScript, which controls DOM and runtime reactivity at the output.                Instead of interpreting templates directly in the browser.                ',h('br',{}),'RivoX analyzes the source code at the compilation stage, optimizes it,                generates an intermediate representation, and eventually creates an optimized JavaScript file                that starts building the DOM and managing reactivity in runtime.'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Below is the full path of the ',h('span',{class: 'rivox-keywork-highlighter'},'.rvx'),'                 file from the Compile button to the full embedding in the browser:'),h('div',{class: 'rivox-block-section-container'},h('div',{class: 'rivox-block-section-header'},h('p',{class: 'rivox-block-section-title'},'The full cycle of the .rvx file')),h('hr',{class: 'rivox-block-section-divider'}),h('div',{class: 'rivox-block-section-content'},h('div',{class: 'rivox-block-section-left'},h('div',{class: 'rivox-flow'},h('p',{class: 'rivox-step'},'Source(.rvx)'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'Lexical Analysis'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'Parsing'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'Abstract Syntax Tree (AST)'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'Semantic Analysis'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'JavaScript Generation'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'RivoX Runtime'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step step-done'},'Browser DOM'))))),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Since the compiler analyzes everything at compile time,                 this allows you to cause an error before generating JavaScript and prevent incorrect code                 from entering the final JavaScript.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Semantic Analysis'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'After compiling the ',h('span',{class: 'rivox-keywork-highlighter'},'.rvx'),' file,                 semantic analysis is started.                 This is a very important intermediate step after compilation,                 because it will reveal all the semantic errors that could have been made in the ',h('span',{class: 'rivox-keywork-highlighter'},'.rvx'),' file.'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'It is he who informs that children have been passed to the input element,                 although by convention HTML void tags cannot have children.                 Or that <img should have an src.                ',h('br',{}),'By default, such errors cause the compiler to crash,                 then you can configure it to simply issue a warning, and generation continues.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Runtime'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Runtime performs everything just not as large a set of tasks as the compiler does,                here is a list of tasks that runtime performs:'),Rivox.rvxForBlock(['Create DOM elements','Registering reactivity bindings','Handling events','Updating affected DOM nodes'],(item,index) => [h('ul',{class: 'rivox-list'},h('li',{class: 'rivox-list-item'},item))]),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'And that is why the runtime environment does not analyze the template and                 even more so compile them, but puts all its efforts into creating an optimized DOM                 and managing reactive states.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Reactivity'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Even at the compilation stage, a variable that will be reactive is marked with a special describe                construct, and when the runtime environment sees it,                 it understands that it is a reactive variable and not static content.                ',h('br',{}),'When a reactive variable is created, a link to a node in the DOM is attached to it,                 so that the content referenced by the reactive variable can be updated                 point-by-point without redrawing the entire DOM.'),h('hr',{class: 'rivox-main-content-hr'}),h('div',{class: 'rivox-block-section-container'},h('div',{class: 'rivox-block-section-header'},h('p',{class: 'rivox-block-section-title'},'Architecture Note')),h('hr',{class: 'rivox-block-section-divider'}),h('div',{class: 'rivox-block-section-content'},h('div',{class: 'rivox-block-section-left'},h('p',{color: 'gray'},'* The RivoX architecture is intentionally split into two independent parts:                             ',h('br',{}),'a compiler responsible for analysis and JavaScript generation,                             and ',h('br',{}),'a lightweight runtime responsible only for                             rendering and reactive DOM updates. *')))));
}
,onMount() {
}
};
}
Architecture.toc = ['RivoX Architecture','Compiler','Semantic Analysis','Runtime','Reactivity'];

function render() {
return [h('div',{class: 'rivox-sub-app-container'},h(RivoxHeader,{}),h('div',{class: 'rivox-app-content-container'},h('aside',{class: 'rivox-sidebar'},h(RivoxSideBar,{})),h('main',{class: 'rivox-docs-main'},h(currentPage,{})),h('aside',{class: 'rivox-props'},h(TableOfContent,{tocContent: currentTocContet}))))];
}

    const page = Architecture;
    const currentPage = Rivox.createState(page);
    const currentTocContet = Rivox.createState(page.toc ? page.toc : []); 

/* Generate DOM when site is loaded */
const app = Rivox.mount(render());
document.getElementById('app').appendChild(app);
