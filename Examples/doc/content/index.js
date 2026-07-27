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
return h('div',{class: 'rivox-sidebar-main-container'},h('div',{class: 'rivox-sidebar-section-container'},h('p',{class: 'rivox-sidebar-title rivox-mb-10'},'Introduction'),Rivox.rvxForBlock([{title: 'What is RivoX?', link: Test},{title: 'Why RivoX?', link: WhyRivox},{title: 'Architecture overview', link: Architecture}],(item,index) => [h('p',{onClick: () => ChangePage(item.link),class: 'rivox-sidebar-section-item'},item.title)])),h('div',{class: 'rivox-sidebar-section-container rivox-mt-20'},h('p',{class: 'rivox-sidebar-title rivox-mb-10'},'Getting Started'),Rivox.rvxForBlock([{title: 'Installation', link: Installation},{title: 'Create your first project', link: CreateProject}],(item,index) => [h('p',{onClick: () => ChangePage(item.link),class: 'rivox-sidebar-section-item'},item.title)])),h('div',{class: 'rivox-sidebar-section-container rivox-mt-20'},h('p',{class: 'rivox-sidebar-title rivox-mb-10'},'RivoX Basics'),Rivox.rvxForBlock([{title: 'Views', link: ''},{title: 'Element', link: ''},{title: 'Attribute', link: ''},{title: 'Style', link: ''},{title: 'Event', link: ''}],(item,index) => [h('a',{href: item.link,class: 'rivox-sidebar-section-item'},item.title)])),h('div',{class: 'rivox-sidebar-section-container rivox-mt-20'},h('p',{class: 'rivox-sidebar-title rivox-mb-10'},'Components'),Rivox.rvxForBlock([{title: 'Declare component', link: ''},{title: 'Component props', link: ''},{title: 'Component scope', link: ''},{title: 'Static constants', link: ''},{title: 'Component composition', link: ''}],(item,index) => [h('a',{href: item.link,class: 'rivox-sidebar-section-item'},item.title)])),h('div',{class: 'rivox-sidebar-section-container rivox-mt-20'},h('p',{class: 'rivox-sidebar-title rivox-mb-10'},'Control Flow'),Rivox.rvxForBlock([{title: 'Conditional rendering', link: ''},{title: 'Loops', link: ''}],(item,index) => [h('a',{href: item.link,class: 'rivox-sidebar-section-item'},item.title)])),h('div',{class: 'rivox-sidebar-section-container rivox-mt-20'},h('p',{class: 'rivox-sidebar-title rivox-mb-10'},'Built-in Features'),Rivox.rvxForBlock([{title: 'import', link: ''},{title: 'Static', link: ''},{title: 'Assets', link: ''}],(item,index) => [h('a',{href: item.link,class: 'rivox-sidebar-section-item'},item.title)])),h('div',{class: 'rivox-sidebar-section-container rivox-mt-20'},h('p',{class: 'rivox-sidebar-title rivox-mb-10'},'Advanced'),Rivox.rvxForBlock([{title: 'Compiler', link: ''},{title: 'AST', link: ''},{title: 'Code Generation', link: ''},{title: 'Plugins', link: ''},{title: 'Custom extension', link: ''}],(item,index) => [h('a',{href: item.link,class: 'rivox-sidebar-section-item'},item.title)])),h('div',{class: 'rivox-sidebar-section-container rivox-mt-20'},h('p',{class: 'rivox-sidebar-title rivox-mb-10'},'Reference'),Rivox.rvxForBlock([{title: 'DSL Syntax', link: ''},{title: 'Error Codes', link: ''},{title: 'API', link: ''}],(item,index) => [h('a',{href: item.link,class: 'rivox-sidebar-section-item'},item.title)])),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Powered by RivoX framework'));
}
,onMount() {
}
};
}
function Installation() {
return {type: 'component',setup() {
}
,render() {
return h('div',{},h('p',{class: 'rivox-content-navigation'},'RivoX > Documentation > Getting Started > ',h('span',{class: 'rivox-content-navigation-active'},'Installation')),h('p',{class: 'rivox-main-title-of-page',id: 'What_is_RivoX'},'Installation'),h('p',{class: 'rivox-main-content-updated-date'},'Last update: 26 Jule, 2026'));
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
return h('div',{},h('p',{class: 'rivox-content-navigation'},'RivoX > Documentation > Introduction > ',h('span',{class: 'rivox-content-navigation-active'},'Architecture')),h('p',{class: 'rivox-main-title-of-page',id: 'What_is_RivoX'},'RivoX Architecture'),h('p',{class: 'rivox-main-content-updated-date'},'Last update: 26 Jule, 2026'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'The RivoX architecture was designed so that at the compilation stage everything                was compiled as much as possible, and everything that does not require                compilation got into the runtime.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Compiler'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'RivoX is a compiled language that allows you to compile the ',h('span',{class: 'rivox-keywork-highlighter'},'.rvx'),' source file                and create optimized JavaScript, which controls DOM and runtime reactivity at the output.                Instead of interpreting templates directly in the browser.                ',h('br',{}),'RivoX analyzes the source code at the compilation stage, optimizes it,                generates an intermediate representation, and eventually creates an optimized JavaScript file                that starts building the DOM and managing reactivity in runtime.'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Below is the full path of the ',h('span',{class: 'rivox-keywork-highlighter'},'.rvx'),'                 file from the Compile button to the full embedding in the browser:'),h('div',{class: 'rivox-block-section-container'},h('div',{class: 'rivox-block-section-header'},h('p',{class: 'rivox-block-section-title'},'The full cycle of the .rvx file')),h('hr',{class: 'rivox-block-section-divider'}),h('div',{class: 'rivox-block-section-content'},h('div',{class: 'rivox-block-section-left'},h('div',{class: 'rivox-flow'},h('p',{class: 'rivox-step'},'Source(.rvx)'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'Lexical Analysis'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'Parsing'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'Abstract Syntax Tree (AST)'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'Semantic Analysis'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'JavaScript Generation'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step'},'RivoX Runtime'),h('p',{class: 'rivox-arrow'},'↓'),h('p',{class: 'rivox-step step-done'},'Browser DOM'))))),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Since the compiler analyzes everything at compile time,                 this allows you to cause an error before generating JavaScript and prevent incorrect code                 from entering the final JavaScript.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Semantic Analysis'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'After compiling the ',h('span',{class: 'rivox-keywork-highlighter'},'.rvx'),' file,                 semantic analysis is started.                 This is a very important intermediate step after compilation,                 because it will reveal all the semantic errors that could have been made in the ',h('span',{class: 'rivox-keywork-highlighter'},'.rvx'),' file.'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'It is he who informs that children have been passed to the input element,                 although by convention HTML void tags cannot have children.                 Or that <img should have an src.                ',h('br',{}),'By default, such errors cause the compiler to crash,                 then you can configure it to simply issue a warning, and generation continues.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Runtime'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Runtime performs everything just not as large a set of tasks as the compiler does,                here is a list of tasks that runtime performs:'),Rivox.rvxForBlock(['Create DOM elements','Registering reactivity bindings','Handling events','Updating affected DOM nodes'],(item,index) => [h('ul',{class: 'rivox-list'},h('li',{class: 'rivox-list-item'},item))]),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'And that is why the runtime environment does not analyze the template and                 even more so compile them, but puts all its efforts into creating an optimized DOM                 and managing reactive states.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Reactivity'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Even at the compilation stage, a variable that will be reactive is marked with a special describe                construct, and when the runtime environment sees it,                 it understands that it is a reactive variable and not static content.                ',h('br',{}),'When a reactive variable is created, a link to a node in the DOM is attached to it,                 so that the content referenced by the reactive variable can be updated                 point-by-point without redrawing the entire DOM.'),h('hr',{class: 'rivox-main-content-hr'}),h(TipBlock,{keyword: 'Note:',mainText: ' The RivoX architecture is intentionally split into two independent parts: a compiler responsible for analysis and JavaScript generation,and a lightweight runtime responsible only for rendering and reactive DOM updates.'}));
}
,onMount() {
}
};
}
Architecture.toc = ['RivoX Architecture','Compiler','Semantic Analysis','Runtime','Reactivity'];
function CreateProject() {
return {type: 'component',setup() {
}
,render() {
return h('div',{},h('p',{class: 'rivox-content-navigation'},'RivoX > Documentation > Getting Started > ',h('span',{class: 'rivox-content-navigation-active'},'Create Your First Project')),h('p',{class: 'rivox-main-title-of-page',id: 'What_is_RivoX'},'Create Your First Project'),h('p',{class: 'rivox-main-content-updated-date'},'Last update: 26 Jule, 2026'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'This page will provide instructions on how to create your first project and how to launch it.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Verify the Installation'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'After installing RivoX, run the command:'),h('div',{class: 'rivox-block-section-container'},h('div',{class: 'rivox-block-section-header'},h('p',{class: 'rivox-block-section-title'},'Terminal: Check RivoX')),h('hr',{class: 'rivox-block-section-divider'}),h('div',{class: 'rivox-block-section-content',gap: '0px'},h('span',{class: 'rivox-code-template-starter'},'> '),h('span',{class: 'rivox-code-template-warning'},'rivox'),h('span',{class: 'rivox-code-template-white'},'version'))),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'If RivoX is installed correctly, you should see the following output:'),h('div',{class: 'rivox-block-section-container'},h('div',{class: 'rivox-block-section-header'},h('p',{class: 'rivox-block-section-title'},'Terminal: RivoX output data')),h('hr',{class: 'rivox-block-section-divider'}),h('div',{class: 'rivox-block-section-content',gap: '0px'},h('span',{class: 'rivox-code-template-starter'},'> '),h('span',{class: 'rivox-code-template-white'},'rivox 0.1.0(Candy Explosion)'))),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Folder Selection'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Before creating a project, you need to specify the folder where the RivoX project will be created.                 To do this, write in the terminal window:'),h('div',{class: 'rivox-block-section-container'},h('div',{class: 'rivox-block-section-header'},h('p',{class: 'rivox-block-section-title'},'Terminal: cd command')),h('hr',{class: 'rivox-block-section-divider'}),h('div',{class: 'rivox-block-section-content',gap: '0px'},h('span',{class: 'rivox-code-template-starter'},'> '),h('span',{class: 'rivox-code-template-warning'},'cd'),h('span',{class: 'rivox-code-template-white'},'MyNewApp'))),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'This is required so that when RivoX starts creating a project,                 the command prompt correctly transmits the path to the folder                 where you want to create the project.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Create Project'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'After checking that RivoX has been correctly installed in the system and selecting                 the destination folder,                the following command will create a project from the template:'),h('div',{class: 'rivox-block-section-container'},h('div',{class: 'rivox-block-section-header'},h('p',{class: 'rivox-block-section-title'},'Terminal: CreateProject')),h('hr',{class: 'rivox-block-section-divider'}),h('div',{class: 'rivox-block-section-content',gap: '0px'},h('span',{class: 'rivox-code-template-starter'},'> '),h('span',{class: 'rivox-code-template-warning'},'rivox '),h('span',{class: 'rivox-code-template-white'},'create-project MyFirstApp'))),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'The command is quite simple, it has only one argument.                In it, you specify the name of the new project.'),h(TipBlock,{keyword: 'Important:',mainText: ' If a project with the same name already exists, RivoX will not overwrite it. The compiler will display an error instead.'}),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Project Structure'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'After the successful creation of the project,                 a project will appear in the folder that you specified,                 which will have the following structure:'),h('div',{class: 'rivox-app-project-structure-container'},h('div',{class: 'rivox-app-project-structure-header'},h('p',{class: 'rivox-block-section-title'},'MyFirstApp folder structure')),h('hr',{class: 'rivox-app-project-structure-divider'}),h('div',{class: 'rivox-app-project-structure-content',gap: '0px'},h('div',{class: 'rivox-app-project-structure-structure-tree'},h('p',{class: 'rivox-app-project-structure-folder rivox-app-project-structure-indent-0'},'MyFirstApp/'),h('p',{class: 'rivox-app-project-structure-folder rivox-app-project-structure-indent-1'},'├── content/'),h('p',{class: 'rivox-app-project-structure-file rivox-app-project-structure-indent-2'},'├── favicon.png'),h('p',{class: 'rivox-app-project-structure-file rivox-app-project-structure-indent-2'},'├── index.html'),h('p',{class: 'rivox-app-project-structure-file rivox-app-project-structure-indent-2'},'├── index.js'),h('p',{class: 'rivox-app-project-structure-file rivox-app-project-structure-indent-2'},'├── index.rvx'),h('p',{class: 'rivox-app-project-structure-file rivox-app-project-structure-indent-1'},'├── default.json')))),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'Below is a description of each generated project file:'),h(SharedTable,{tableHeadContent: [{name: 'Name', type: 'Type', description: 'description'}],tableBodyContent: [{name: 'MyFirstApp', type: 'Folder', description: 'Root folder of Application'},{name: 'content', type: 'Folder', description: 'Folder containing all the content of the application'},{name: 'index.html', type: 'File', description: 'Template of html'},{name: 'index.js', type: 'File', description: 'Precompiled JavaScript file'},{name: 'default.json', type: 'File', description: 'RivoX configuratin file, needs for launch and build Application. Contains meta-data of project'}]}),h('hr',{class: 'rivox-main-content-hr'}),h(TipBlock,{keyword: 'Congratulate:',mainText: ' Your project has been created and is ready for the first launch. Have Fun!.'}));
}
,onMount() {
}
};
}
CreateProject.toc = ['Create Your First Project','Verify the Installation','Folder Selection','Create Project','Project Structure'];
function ViewPage() {

        const string = "@view{p(color: 'green'){'Hello, World!'}}";
        const nestedElementsSrc = "@view {div(){p() {'First Children'}p() { 'Second Children' }}}";
        const textNodeSrc = "@view {p() {'Hello, World!'}}";
        const builtInVarsSrc = "@view {p() {{staticVarInP /* <--- Its static variable with text 'Hello, World!' */}}}";
        const conditionalRenderingSrc = "@view{@for(item from items){p(color: 'red'){'Text below from items array' {item}}}@if(isShow){ p(color: 'green'){'Text is rendering because isShow = true'}}}";
        const componentRenderingSrc = "@view{Table();}";
    return {type: 'component',setup() {
}
,render() {
return h('div',{},h('p',{class: 'rivox-content-navigation'},'RivoX > Documentation > RivoX Basics > ',h('span',{class: 'rivox-content-navigation-active'},'View')),h('p',{class: 'rivox-main-title-of-page',id: 'What_is_RivoX'},'View'),h('p',{class: 'rivox-main-content-updated-date'},'Last update: 26 Jule, 2026'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'The @view section allows you to build a user interface.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'What is a @view?'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'This is the main section of the entire RivoX DSL.                 The order in which the markup was described in RivoX DSL is the order                 in which it will be displayed after compilation.'),h(CodeSnippet,{title: 'Editor: Simple @view',codeString: string}),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Nesting of elements'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'RivoX supports any nesting of elements:'),h(CodeSnippet,{title: 'Editor: Nesting of elements',codeString: nestedElementsSrc}),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'In the example above, the div container contains two child elements of <p>.                ',h('br',{}),'RivoX is not limited in the number of nested elements.                 ',h('br',{}),'The elements can be nested into each other as deeply as                necessary to build an interface.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Text nodes'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'If the element is not a void tag, you can embed a text node in it, for example:'),h(CodeSnippet,{title: 'Editor: Text nodes',codeString: textNodeSrc}),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'In the example above, a text node was embedded in the paragraph element.                 ',h('br',{}),'Hello, World!. The compiler detects this at build time and                marks the node as static.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Built-in variables'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'If it is necessary to output the value of a variable, then the construction {} is used:'),h(CodeSnippet,{title: 'Editor: Built-in variables',codeString: builtInVarsSrc}),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'In this example, the text node becomes the value of the staticVarinP variable.                ',h('br',{}),'                String literals are written in quotation marks:                Hello, World!                ',h('br',{}),'                And any expressions and variables should be enclosed in curly brackets: {userName}                ',h('br',{}),'                In addition to static variables in the @view section, it is allowed to use variables from the @script                section, including reactive ones.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Conditional rendering'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'The @view section allows you to embed conditional renderers and loops:'),h(CodeSnippet,{title: 'Editor: Conditional rendering',codeString: conditionalRenderingSrc}),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'The @if and @for constructs allow dynamic control of the page content.                 You can learn more about them in the Control Flow section.'),h('hr',{class: 'rivox-main-content-hr'}),h('p',{class: 'rivox-main-title-of-page',id: 'RivoX_Everywhere'},'Components'),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'As the application grows, the size of a single file can increase significantly.                ',h('br',{}),'Components allow you to split the interface into independent parts,                 reuse the code, and simplify project maintenance:'),h(CodeSnippet,{title: 'Editor: Components',codeString: componentRenderingSrc}),h('p',{class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30'},'To call a component, you need to call him by name.                 ',h('br',{}),'The component name must be capitalized, which is how the compiler                understands that the component is being called here.'));
}
,onMount() {
}
};
}
ViewPage.toc = ['View','What is a @view?','Nesting of elements','Text nodes','Built-in variables','Conditional rendering','Components'];
function SharedTable(tableProps) {
tableProps = {tableHeadContent: [{}],tableBodyContent: [{}],...tableProps};
return {type: 'component',setup() {
}
,render() {
return h('div',{},h('table',{class: 'rivox-app-sctructure-table'},h('tr',{},Rivox.rvxForBlock(tableProps.tableHeadContent,(item,index) => [h('th',{class: 'rivox-table-th'},item.name),h('th',{class: 'rivox-table-th'},item.type),h('th',{class: 'rivox-table-th'},item.description)])),Rivox.rvxForBlock(tableProps.tableBodyContent,(item,index) => [h('tr',{class: 'rivox-table-tr'},h('td',{class: 'rivox-table-td'},item.name),h('td',{class: 'rivox-table-td'},item.type),h('td',{class: 'rivox-table-td'},item.description))])));
}
,onMount() {
}
};
}
function TipBlock(tipProps) {
tipProps = {keyword: '',mainText: '',...tipProps};
return {type: 'component',setup() {
}
,render() {
return h('div',{class: 'rivox-tip-block'},h('p',{},h('span',{fontWeight: 'bold'},tipProps.keyword),tipProps.mainText));
}
,onMount() {
}
};
}
function CodeSnippet(codeProps) {
codeProps = {title: 'Editor',codeString: '',userSelect: 'text',...codeProps};

        function copyCode(sourceString)
        {
            navigator.clipboard.writeText(FormatRvxCode(sourceString));
        }

        function EscapeHtml(str) {
            return str.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
        }

        function FormatRvxCode(code)
        {
            let result = '';
            let depth = 0;
            let i = 0;

            while (i < code.length)
            {
                const char = code[i];

                if (char === '{')
                {
                    depth++;
                    result += '{\n' + '    '.repeat(depth);
                    i++;
                }
                else if (char === '}')
                {
                    depth--;
                    result = result.trimEnd() + '\n' + '    '.repeat(depth) + '}\n' + '    '.repeat(depth);
                    i++;
                }
                else
                {
                    result += char;
                    i++;
                }
            }

            return result;
        }

        function HighlightTokens(code)
        {
            const rules = [
                { type: 'directive', regex: /@[a-zA-Z0-9_]+/ },
                { type: 'string', regex: /"[^"]*"|'[^']*'/ },
                { type: 'punctuation', regex: /[{}()]/ },
                { type: 'attribute', regex: /[a-zA-Z][a-zA-Z0-9_-]*(?=\s*:)/ },
                { type: 'identifier', regex: /[a-zA-Z_][a-zA-Z0-9_]*/ },
            ];
        
            let result = '';
            let remaining = code;
        
            while (remaining.length > 0)
            {
                let matched = false;
                for (const rule of rules)
                {
                    const match = remaining.match(new RegExp('^(' + rule.regex.source + ')'));
                    if (match)
                    {
                        result += `<span class="rvx-${rule.type}">${EscapeHtml(match[0])}</span>`;
                        remaining = remaining.slice(match[0].length);
                        matched = true;
                        break;
                    }
                }
                if (!matched)
                {
                    result += EscapeHtml(remaining[0]);
                    remaining = remaining.slice(1);
                }
            }
        
            return result;
        }

        function RenderHighlightedCode(code)
        {
            const formatted = FormatRvxCode(code);
            return HighlightTokens(formatted); 
        }
    return {type: 'component',setup() {
}
,render() {
return h('div',{class: 'rivox-block-section-container'},h('div',{class: 'rivox-block-section-header'},h('p',{class: 'rivox-block-section-title'},h('p',{},codeProps.title)),h('button',{onClick: () => copyCode(codeProps.codeString)},'Copy')),h('hr',{class: 'rivox-block-section-divider'}),h('div',{class: 'rivox-block-section-content',gap: '0px',userSelect: codeProps.userSelect},h('pre',{color: 'white',lineHeight: '1.7'},h('code',{innerHTML: RenderHighlightedCode(codeProps.codeString)}))));
}
,onMount() {
}
};
}

function render() {
return [h('div',{class: 'rivox-sub-app-container'},h(RivoxHeader,{}),h('div',{class: 'rivox-app-content-container'},h('aside',{class: 'rivox-sidebar'},h(RivoxSideBar,{})),h('main',{class: 'rivox-docs-main'},h(currentPage,{})),h('aside',{class: 'rivox-props'},h(TableOfContent,{tocContent: currentTocContet}))))];
}

    const page = ViewPage;
    const currentPage = Rivox.createState(page);
    const currentTocContet = Rivox.createState(page.toc ? page.toc : []); 

/* Generate DOM when site is loaded */
const app = Rivox.mount(render());
document.getElementById('app').appendChild(app);
