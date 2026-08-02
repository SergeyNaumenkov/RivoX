import { h, Rivox } from './modules/Rivox/index.js'
function CodeSnippet(codeProps) {
    codeProps = { title: 'Editor', codeString: '', userSelect: 'text', ...codeProps };

    let lastTimer;
    function copyCode(sourceString) {
        navigator.clipboard.writeText(FormatRvxCode(sourceString));

        // Change Text
        const button = document.getElementById('button-copy-code');
        button.innerText = 'Copied ✓';
        button.classList.add('rivox-button-copy-done');

        clearTimeout(lastTimer);

        lastTimer = setTimeout(() => {
            button.innerText = "Copy";
            button.classList.remove('rivox-button-copy-done');
        }, 3000);
    }

    function EscapeHtml(str) {
        return str.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
    }

    function FormatRvxCode(code) {
        let result = '';
        let depth = 0;
        let i = 0;

        while (i < code.length) {
            const char = code[i];

            if (char === '{') {
                depth++;
                result += '{\n' + '    '.repeat(depth);
                i++;
            }
            else if (char === '}') {
                depth--;
                result = result.trimEnd() + '\n' + '    '.repeat(depth) + '}\n' + '    '.repeat(depth);
                i++;
            }
            else if (char === ';') {
                console.log(';');
                result = result.trimEnd() + ';' + '\n';
                i++;
            }
            else {
                result += char;
                i++;
            }
        }

        return result;
    }

    function HighlightTokens(code) {
        const rules = [
            { type: 'directive', regex: /@[a-zA-Z0-9_]+/ },
            { type: 'string', regex: /"[^"]*"|'[^']*'/ },
            { type: 'punctuation', regex: /[{}()]/ },
            { type: 'attribute', regex: /[a-zA-Z][a-zA-Z0-9_-]*(?=\s*:)/ },
            { type: 'identifier', regex: /[a-zA-Z_][a-zA-Z0-9_]*/ },
        ];

        let result = '';
        let remaining = code;

        while (remaining.length > 0) {
            let matched = false;
            for (const rule of rules) {
                const match = remaining.match(new RegExp('^(' + rule.regex.source + ')'));
                if (match) {
                    result += `<span class="rvx-${rule.type}">${EscapeHtml(match[0])}</span>`;
                    remaining = remaining.slice(match[0].length);
                    matched = true;
                    break;
                }
            }
            if (!matched) {
                result += EscapeHtml(remaining[0]);
                remaining = remaining.slice(1);
            }
        }

        return result;
    }

    function RenderHighlightedCode(code) {
        const formatted = FormatRvxCode(code);
        return HighlightTokens(formatted);
    }
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', { class: 'rivox-block-section-container' }, h('div', { class: 'rivox-block-section-header' }, h('p', { class: 'rivox-block-section-title' }, h('p', {}, codeProps.title)), h('button', { id: 'button-copy-code', onClick: () => copyCode(codeProps.codeString), class: 'rivox-block-section-header-button-copy' }, 'Copy')), h('hr', { class: 'rivox-block-section-divider' }), h('div', { class: 'rivox-block-section-content', gap: '0px', userSelect: codeProps.userSelect }, h('pre', { color: 'white', lineHeight: '1.7' }, h('code', { innerHTML: RenderHighlightedCode(codeProps.codeString) }))));
        }
        , onMount() {
        }
    };
}
function ElementPage() {
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', {}, h('p', { class: 'rivox-content-navigation' }, 'RivoX > Documentation > RivoX Basics > ', h('span', { class: 'rivox-content-navigation-active' }, 'Element')), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'Element'), h('p', { class: 'rivox-main-content-updated-date' }, 'Last update: 26 Jule, 2026'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'The elements allow you to describe the page as it should eventually look on the site.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'Element Declaration'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'All elements in RivoX are named the same as in HTML:'), h(CodeSnippet, { title: 'Editor: Element Names', codeString: '@view { div() {} p() {} input() {} span() {} }' }), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'From the example above, you can see that all the elements are named the same as in HMTL.\r\n                ', h('br', {}), 'Moreover, if there is no such element in HTML, such a call will still be valid and the compiler will skip it,\r\n                because runtime can process its own element names.'), h(TipBlock, { keyword: 'Important:', mainText: ' The only exception is that if you call an element with a capital character, it will already be a call to the RivoX component, if the compiler does not find it, it will give a compilation error that this component was not found.' }), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'Element Attributes'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'All elements support attribute passing, and all attributes are passed in \'()\' brackets following the element name:'), h(CodeSnippet, { title: 'Editor: Element Attributes', codeString: '@view{p(color: \'white\', fontSize: \'30px\'){}}' }), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'The attribute names match the names of CSS properties used in inline HTML styles.\r\n                ', h('br', {}), 'There are also no restrictions, if the attribute is not known to HTML, then the compiler\r\n                will skip it anyway. This is done for compatibility with custom elements that the user can define, \r\n                for example:'), h(CodeSnippet, { title: 'Editor: Custom Element Declaration', codeString: '@view{myElement(elementID: \'itsIdForCustomElement\'){\'Its text in my custom element\'}}' }), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'The attribute value can be either a ', h('span', { class: 'rvx-string' }, 'string'), ', \r\n                a ', h('span', { class: 'rvx-number' }, 'number'), ', \r\n                or a ', h('span', { class: 'rvx-keyword' }, 'boolean'), ' value.\r\n                ', h('br', {}), 'The attribute value can also be not only a static value, but also the transfer of reactive variables or static variables from the local\r\n                component space is allowed:'), h(CodeSnippet, { title: 'Editor: Variable in Attributes', codeString: 'static stTextColor = \'red\';@view{p(color: stTextColor){\'Its text is red\'}}' }), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'Child elements'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'An element that is not a void tag may have child elements:'), h(CodeSnippet, { title: 'Editor: Nested Elements', codeString: '@view{div(){p(){\'Its text in div element\'}}}' }), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'The maximum nesting of child elements is unlimited, \r\n                you can nest an element within an element as much as the markup requires.\r\n                ', h('br', {}), 'It is allowed to pass not only elements into nesting, but also reactive variables or static variables:'), h(CodeSnippet, { title: 'Editor: Static variable', codeString: 'static stText = \'Its text from static variable\';@view{div(){p(){{stText}}}}' }), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'In the case of static, at the compilation stage, the ready-made string \'Its text from static variable\' \r\n                is inserted instead of {stText}. \r\n                ', h('br', {}), 'After compilation is complete, this variable no longer exists..\r\n                ', h('br', {}), 'If a reactive variable is used, runtime creates a link between the DOM node and this variable. \r\n                When the value changes, only the associated section of the tree is updated, without completely redrawing the page.'));
        }
        , onMount() {
        }
    };
}
ElementPage.toc = ['Element', 'Element Declaration', 'Element Attributes', 'Child elements'];
function RivoxHeader() {

    function GoToHome() {
        currentPage.set(General);
        currentTocContet.set([]);

        isShowProps.set(false);
    }

    function GoToDocumentation() {
        currentPage.set(Test);
        currentTocContet.set(Test.toc);

        isShowProps.set(true);
    }

    function GoToAbout() {
        GoToHome();
    }
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('header', { class: 'rivox-header-main-container' }, h('div', { class: 'rivox-header-sub-container' }, h('div', { class: 'rivox-header-left-block' }, h('p', { onClick: () => GoToHome(), class: 'rivox-header-logo-text', title: 'Go to homepage' }, 'RivoX'), Rivox.rvxForBlock([{ title: 'General', link: GoToHome }, { title: 'Docs', link: GoToDocumentation }, { title: 'About', link: GoToAbout }], (item, index) => [h('p', { onClick: item.link, class: 'rivox-header-link' }, item.title)])), h('div', { class: 'rivox-header-right-block' }, h('input', { placeholder: 'Search documentation', class: 'rivox-header-input-search' }), h('a', { href: 'https://github.com/SergeyNaumenkov/RivoX', class: 'rivox-header-button-link' }, 'GitHub'))));
        }
        , onMount() {
        }
    };
}
function General() {

    function Start() {
        console.log('Started');
        const page = Test;
        currentPage.set(page);
        currentTocContet.set(page.toc);

        isShowProps.set(true);
    }
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', { class: 'rivox-general-main' }, h('div', { class: 'rivox-general-container' }, h('p', { class: 'rivox-general-title' }, 'RivoX'), h('p', { class: 'rivox-general-sub-title rivox-mt-30' }, 'The Compiled Frontend Framework'), h('p', { class: 'rivox-general-desc-text rivox-mt-30' }, 'A modern frontend framework with its own DSL that compiles into efficient JavaScript. \r\n                    Build interactive web applications with compile-time optimizations and targeted \r\n                    DOM updates without a Virtual DOM.'), h('div', { display: 'flex' }, h('button', { class: 'rivox-active-button-general', onClick: Start }, 'Documentation'), h('a', { class: 'rivox-active-button-github', marginLeft: '15px', href: 'https://github.com/SergeyNaumenkov/RivoX' }, 'Github'))));
        }
        , onMount() {
        }
    };
}
function TableOfContent(main) {
    main = { tocContent: [], ...main };
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', {}, h('p', { color: 'white' }, 'On This Page:'), h('div', { class: 'rivox-mt-30' }, Rivox.rvxForBlock(main.tocContent, (item, index) => [h('ul', { class: 'rivox-toc-list-item' }, h('li', {}, item))])));
        }
        , onMount() {
        }
    };
}
function RivoxSideBar() {

    function FadeIn(element, callback) {
        const item = document.getElementById(element);

        item.style.transition = "opacity .25s ease";
        item.style.opacity = "0";

        setTimeout(() => {
            callback();

            requestAnimationFrame(() => {
                const newItem = document.getElementById(element);

                newItem.style.transition = "opacity .25s ease";
                newItem.style.opacity = "1";
            });

        }, 250);
    }

    function ChangePage(page, id = "") {
        const container = document.getElementById("main-docs-container");
        container.scrollTo({
            top: 0,
            behavior: 'smooth'
        });

        FadeIn("main-docs-container", () => {
            currentPage.set(page);
            currentTocContet.set(page.toc);
        });

        FadeIn("main-props-container", () => {
        });

        SetActiveItem(id);
    }

    function SetActiveItem(itemID) {
        const item = document.getElementById(itemID);

        const activeItems = document.querySelectorAll(
            ".rivox-sidebar-section-item-active"
        );

        activeItems.forEach(element => {
            element.classList.remove("rivox-sidebar-section-item-active");
        });

        item.classList.add("rivox-sidebar-section-item-active");
    }

    function onMount() {
        SetActiveItem("What is RivoX?");
        console.log('mount');
    }
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', { class: 'rivox-sidebar-main-container' }, h('div', { class: 'rivox-sidebar-section-container' }, h('p', { class: 'rivox-sidebar-title rivox-mb-10' }, 'Introduction'), Rivox.rvxForBlock([{ title: 'What is RivoX?', link: Test }, { title: 'Why RivoX?', link: WhyRivox }, { title: 'Architecture overview', link: Architecture }], (item, index) => [h('p', { onClick: () => ChangePage(item.link, item.title), class: 'rivox-sidebar-section-item', id: item.title }, item.title)])), h('div', { class: 'rivox-sidebar-section-container rivox-mt-20' }, h('p', { class: 'rivox-sidebar-title rivox-mb-10' }, 'Getting Started'), Rivox.rvxForBlock([{ title: 'Installation', link: Installation }, { title: 'Create your first project', link: CreateProject }], (item, index) => [h('p', { onClick: () => ChangePage(item.link, item.title), class: 'rivox-sidebar-section-item', id: item.title }, item.title)])), h('div', { class: 'rivox-sidebar-section-container rivox-mt-20' }, h('p', { class: 'rivox-sidebar-title rivox-mb-10' }, 'RivoX Basics'), Rivox.rvxForBlock([{ title: 'View', link: ViewPage }, { title: 'Element', link: ElementPage }, { title: 'Event', link: EventPage }], (item, index) => [h('p', { onClick: () => ChangePage(item.link, item.title), class: 'rivox-sidebar-section-item', id: item.title }, item.title)])), h('div', { class: 'rivox-sidebar-section-container rivox-mt-20' }, h('p', { class: 'rivox-sidebar-title rivox-mb-10' }, 'Components'), Rivox.rvxForBlock([{ title: 'Creating Components', link: ComponentCreating }, { title: 'Component Properties', link: ComponentProps }], (item, index) => [h('p', { onClick: () => ChangePage(item.link, item.title), class: 'rivox-sidebar-section-item', id: item.title }, item.title)])), h('div', { class: 'rivox-sidebar-section-container rivox-mt-20' }, h('p', { class: 'rivox-sidebar-title rivox-mb-10' }, 'Control Flow'), Rivox.rvxForBlock([{ title: 'Conditional rendering', link: ConditionalRendering }, { title: 'Loops', link: LoopRendering }], (item, index) => [h('p', { onClick: () => ChangePage(item.link, item.title), class: 'rivox-sidebar-section-item', id: item.title }, item.title)])), h('div', { class: 'rivox-sidebar-section-container rivox-mt-20' }, h('p', { class: 'rivox-sidebar-title rivox-mb-10' }, 'Reference'), Rivox.rvxForBlock([{ title: 'Error Codes', link: '' }], (item, index) => [h('p', { onClick: () => ChangePage(item.link, item.title), class: 'rivox-sidebar-section-item', id: item.title }, item.title)])), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'Powered by RivoX framework'));
        }
        , onMount() {

            SetActiveItem("What is RivoX?");
            console.log('mount');
        }
    };
}
function WhyRivox() {
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', {}, h('p', { class: 'rivox-content-navigation' }, 'RivoX > Documentation > Introduction > ', h('span', { class: 'rivox-content-navigation-active' }, 'Why Rivox?')), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'Why RivoX?'), h('p', { class: 'rivox-main-content-updated-date' }, 'Last update: 26 Jule, 2026'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'This page will tell you why and why RivoX was created.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: '___' }, 'Different approach to development'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'RivoX does not position itself as a killer of other framworks,\r\n                 but exists in order to allocate its own for projects where \r\n                 it is possible to use a single language, using three different \r\n                 ecosystems for this purpose.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: '___' }, 'Built around compilation'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'Almost all popular and modern frameworks use interpretation for their system,\r\n                which does most of its work in the browser,\r\n                but RivoX has taken a different path and compiles most of it on the server side rather \r\n                than the clients browser. This approach allows:'), Rivox.rvxForBlock(['A optimize generated code', 'A validate component structure', 'A detect common mistake before the application runs', 'A generate lightweight JavaScript'], (item, index) => [h('ul', { class: 'rivox-list' }, h('li', { class: 'rivox-list-item' }, item))]), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: '___' }, 'Without Virtual DOM'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'Many frameworks are based on Virtual DOM,\r\n                which requires you to create a new virtual tree after each change, \r\n                compare it with the old virtual tree, and if you find a change in the tree,\r\n                apply it. For small sites, this approach is cheap,\r\n                but if the site is large in terms of the amount of content,\r\n                then there may be different consequences.'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'Initially, RivoX followed the same path of dynamic content updates,\r\n                 but later the system was modified.'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'However, since RivoX is compilable, a different principle of reactive data update was chosen for it.\r\n                When compiling the DSL source code, the compiler can see where the reactive variable is used\r\n                and where the static variable is used.\r\n                ', h('br', {}), 'For reactive variables, the compiler generates a call into the runtime,\r\n                which registers a subscription and remembers exactly which DOM node depends on that variable.\r\n                ', h('br', {}), 'When the site changes this variable, the runtime does not go through the entire tree, \r\n                it just looks up the node that was saved in the subscription and simply redraws it.\r\n                ', h('br', {}), 'This approach allows you to get rid of the heavy calculation of two virtual trees.'), h('div', { class: 'rivox-block-section-container' }, h('div', { class: 'rivox-block-section-header' }, h('p', { class: 'rivox-block-section-title' }, 'Comparing the two approaches')), h('hr', { class: 'rivox-block-section-divider' }), h('div', { class: 'rivox-block-section-content' }, h('div', { class: 'rivox-block-section-left' }, h('p', {}, 'Compiled(RivoX)'), h('div', { class: 'rivox-flow' }, h('p', { class: 'rivox-step' }, 'RivoX Source'), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step' }, 'Compiler'), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step' }, 'Register subscribe'), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step' }, 'State Change'), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step step-done' }, 'Point-update in DOM'))), h('div', { class: 'rivox-block-section-right' }, h('p', {}, 'Interpreted(VDOM)'), h('div', { class: 'rivox-flow' }, h('p', { class: 'rivox-step' }, 'Source '), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step' }, 'Interpreter '), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step' }, 'Create Virtual Tree'), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step' }, 'State Change'), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step' }, 'Render Virtual DOM'), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step' }, 'Diff'), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step step-done' }, 'Patch DOM'))))), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: '___' }, 'Compile-time diagnostics'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'Since RivoX is a compiled language, \r\n                it runs an analyzer at the compilation stage, \r\n                which performs diagnostics of the original ', h('span', { class: 'rivox-keywork-highlighter' }, '.rvx'), ' file. \r\n                This allows the compiler to report detailed diagnostics and stop compilation before invalid JavaScript is generated.'), h('div', { class: 'rivox-block-section-container' }, h('div', { class: 'rivox-block-section-header' }, h('p', { class: 'rivox-block-section-title' }, 'Terminal: RivoX build')), h('hr', { class: 'rivox-block-section-divider' }), h('div', { class: 'rivox-block-section-content', gap: '0px' }, h('span', { class: 'rivox-code-template-starter' }, '> '), h('span', { class: 'rivox-code-template-error' }, '[RVX100]'), h('span', { class: 'rivox-code-template-white' }, 'index.rvx(196,17):'), h('span', { class: 'rivox-code-template-warning' }, 'Expected'), h('span', { class: 'rivox-code-template-ltBlue' }, '{'), h('span', { class: 'rivox-code-template-white' }, 'but got'), h('span', { class: 'rivox-code-template-error' }, '}'))), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'See the Error Codes Reference for a complete list of compiler diagnostics: ', h('span', { class: 'rivox-link-code' }, ' Reference/Error Codes')), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: '___' }, 'Our Approach'), h('div', { class: 'quote-block rivox-mt-30' }, h('p', { class: 'quote-block-title' }, 'Our Approach'), h('div', { class: 'quote-block-main-content' }, h('p', { class: 'quote-block-text' }, 'Compile ', h('span', { class: 'quote-block-text-mark' }, 'more.')), h('p', { class: 'quote-block-text' }, 'Execute ', h('span', { class: 'quote-block-text-mark' }, 'less.'))), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'RivoX shifts as much work as possible to compile time,\r\n                    allowing the runtime to focus only on creating and updating the DOM.')));
        }
        , onMount() {
        }
    };
}
WhyRivox.toc = ['Why Rivox?', 'Different approach to developmen', 'Built around compilation', 'Without Virtual DOM', 'Compile-time diagnostics', 'Our Approach'];
function Test() {

    function highlightRvx(code = "@view") {
        const rules = [
            { type: 'keyword', regex: /\b(component|static|import|from|view|script|props|for|if)\b/ }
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
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', {}, h('p', { class: 'rivox-content-navigation' }, 'RivoX > Documentation > Introduction > ', h('span', { class: 'rivox-content-navigation-active' }, 'What is RivoX?')), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'What is Rivox?'), h('p', { class: 'rivox-main-content-updated-date' }, 'Last update: 26 Jule, 2026'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'Welcome to the RivoX documentation!'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'This documentation will help you \r\n                understand what Rivox was created \r\n                for and how it works from the inside.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'RivoX is a compiled, \r\n                full stack framework for creating user interfaces\r\n                and backends in its own language.\r\n                ', h('br', {}), 'Instead of running all the code through the interpreter, \r\n                RivoX compiles the code that is in ', h('span', { class: 'rivox-keywork-highlighter' }, '.rvx'), ' files, \r\n                creating optimized JavaScript output.', h('br', {}), h('span', { fontWeight: 'bold' }, 'RivoX does not use Virtual DOM diffing.')), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'RivoX_Everywhere' }, 'Quick Example'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'Below is a simple RivoX example'), h(CodeSnippet, { title: 'Editor: Example', codeString: '@view{p(color: \'green\'){\'Hello, World!\'}}' }), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'RivoX_Everywhere' }, 'RivoX Everywhere'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'RivoX is designed to create both single-page websites(SPA) and backend websites. \r\n                ', h('br', {}), 'RivoX allows you to implement your backend, \r\n                bypassing the one that comes out of the box, \r\n                thereby giving you full control over the management of the internal part of the site.\r\n                ', h('br', {}), 'RivoX can be used as:'), Rivox.rvxForBlock(['A component framework for Single Page Application sites or large sites', 'A full single page application', 'A full-stack application, using RivoXs built-in backend runtime', 'A full-stack application, using your onw backend'], (item, index) => [h('ul', { class: 'rivox-list' }, h('li', { class: 'rivox-list-item' }, item))]), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'OneFileOneComponent' }, 'One File - One Component'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'RivoX does not follow the path of other frameworks. \r\n                all component content is defined in one file, markup, logic, variables, \r\n                but RivoX will never limit you in this, \r\n                there are times when the file becomes too large, \r\n                and in order to communicate the readability of the source file, \r\n                it needs to be divided, for this, a snippet system will be added to RivoX, \r\n                which allows you to put any parts into separate ones. files to reuse or embed later.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'OneFileOneComponent' }, 'Knowledge'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'For a comfortable understanding of how RivoX works, you will need to know the basics:'), Rivox.rvxForBlock(['HTML', 'CSS', 'JavaScript'], (item, index) => [h('ul', { class: 'rivox-list' }, h('li', { class: 'rivox-list-item' }, item))]));
        }
        , onMount() {
        }
    };
}
Test.toc = ['What Is RivoX?', 'RivoX Everywhere', 'One File - One Component', 'Knowledge'];
function Architecture() {
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', {}, h('p', { class: 'rivox-content-navigation' }, 'RivoX > Documentation > Introduction > ', h('span', { class: 'rivox-content-navigation-active' }, 'Architecture')), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'RivoX Architecture'), h('p', { class: 'rivox-main-content-updated-date' }, 'Last update: 26 Jule, 2026'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'The RivoX architecture was designed so that at the compilation stage everything\r\n                was compiled as much as possible, and everything that does not require\r\n                compilation got into the runtime.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'RivoX_Everywhere' }, 'Compiler'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'RivoX is a compiled language that allows you to compile the ', h('span', { class: 'rivox-keywork-highlighter' }, '.rvx'), ' source file\r\n                and create optimized JavaScript, which controls DOM and runtime reactivity at the output.\r\n                Instead of interpreting templates directly in the browser.\r\n                ', h('br', {}), 'RivoX analyzes the source code at the compilation stage, optimizes it,\r\n                generates an intermediate representation, and eventually creates an optimized JavaScript file\r\n                that starts building the DOM and managing reactivity in runtime.'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'Below is the full path of the ', h('span', { class: 'rivox-keywork-highlighter' }, '.rvx'), ' \r\n                file from the Compile button to the full embedding in the browser:'), h('div', { class: 'rivox-block-section-container' }, h('div', { class: 'rivox-block-section-header' }, h('p', { class: 'rivox-block-section-title' }, 'The full cycle of the .rvx file')), h('hr', { class: 'rivox-block-section-divider' }), h('div', { class: 'rivox-block-section-content' }, h('div', { class: 'rivox-block-section-left' }, h('div', { class: 'rivox-flow' }, h('p', { class: 'rivox-step' }, 'Source(.rvx)'), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step' }, 'Lexical Analysis'), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step' }, 'Parsing'), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step' }, 'Abstract Syntax Tree (AST)'), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step' }, 'Semantic Analysis'), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step' }, 'JavaScript Generation'), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step' }, 'RivoX Runtime'), h('p', { class: 'rivox-arrow' }, '↓'), h('p', { class: 'rivox-step step-done' }, 'Browser DOM'))))), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'Since the compiler analyzes everything at compile time, \r\n                this allows you to cause an error before generating JavaScript and prevent incorrect code \r\n                from entering the final JavaScript.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'RivoX_Everywhere' }, 'Semantic Analysis'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'After compiling the ', h('span', { class: 'rivox-keywork-highlighter' }, '.rvx'), ' file, \r\n                semantic analysis is started. \r\n                This is a very important intermediate step after compilation, \r\n                because it will reveal all the semantic errors that could have been made in the ', h('span', { class: 'rivox-keywork-highlighter' }, '.rvx'), ' file.'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'It is he who informs that children have been passed to the input element, \r\n                although by convention HTML void tags cannot have children. \r\n                Or that <img should have an src.\r\n                ', h('br', {}), 'By default, such errors cause the compiler to crash, \r\n                then you can configure it to simply issue a warning, and generation continues.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'RivoX_Everywhere' }, 'Runtime'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'Runtime performs everything just not as large a set of tasks as the compiler does,\r\n                here is a list of tasks that runtime performs:'), Rivox.rvxForBlock(['Create DOM elements', 'Registering reactivity bindings', 'Handling events', 'Updating affected DOM nodes'], (item, index) => [h('ul', { class: 'rivox-list' }, h('li', { class: 'rivox-list-item' }, item))]), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'And that is why the runtime environment does not analyze the template and \r\n                even more so compile them, but puts all its efforts into creating an optimized DOM \r\n                and managing reactive states.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'RivoX_Everywhere' }, 'Reactivity'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'Even at the compilation stage, a variable that will be reactive is marked with a special describe\r\n                construct, and when the runtime environment sees it, \r\n                it understands that it is a reactive variable and not static content.\r\n                ', h('br', {}), 'When a reactive variable is created, a link to a node in the DOM is attached to it, \r\n                so that the content referenced by the reactive variable can be updated \r\n                point-by-point without redrawing the entire DOM.'), h('hr', { class: 'rivox-main-content-hr' }), h(TipBlock, { keyword: 'Note:', mainText: ' The RivoX architecture is intentionally split into two independent parts: a compiler responsible for analysis and JavaScript generation,and a lightweight runtime responsible only for rendering and reactive DOM updates.' }));
        }
        , onMount() {
        }
    };
}
Architecture.toc = ['RivoX Architecture', 'Compiler', 'Semantic Analysis', 'Runtime', 'Reactivity'];
function Installation() {
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', {}, h('p', { class: 'rivox-content-navigation' }, 'RivoX > Documentation > Getting Started > ', h('span', { class: 'rivox-content-navigation-active' }, 'Installation')), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'Installation'), h('p', { class: 'rivox-main-content-updated-date' }, 'Last update: 26 Jule, 2026'));
        }
        , onMount() {
        }
    };
}
Installation.toc = [];
function CreateProject() {
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', {}, h('p', { class: 'rivox-content-navigation' }, 'RivoX > Documentation > Getting Started > ', h('span', { class: 'rivox-content-navigation-active' }, 'Create Your First Project')), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'Create Your First Project'), h('p', { class: 'rivox-main-content-updated-date' }, 'Last update: 26 Jule, 2026'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'This page will provide instructions on how to create your first project and how to launch it.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'RivoX_Everywhere' }, 'Verify the Installation'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'After installing RivoX, run the command:'), h('div', { class: 'rivox-block-section-container' }, h('div', { class: 'rivox-block-section-header' }, h('p', { class: 'rivox-block-section-title' }, 'Terminal: Check RivoX')), h('hr', { class: 'rivox-block-section-divider' }), h('div', { class: 'rivox-block-section-content', gap: '0px' }, h('span', { class: 'rivox-code-template-starter' }, '> '), h('span', { class: 'rivox-code-template-warning' }, 'rivox'), h('span', { class: 'rivox-code-template-white' }, 'version'))), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'If RivoX is installed correctly, you should see the following output:'), h('div', { class: 'rivox-block-section-container' }, h('div', { class: 'rivox-block-section-header' }, h('p', { class: 'rivox-block-section-title' }, 'Terminal: RivoX output data')), h('hr', { class: 'rivox-block-section-divider' }), h('div', { class: 'rivox-block-section-content', gap: '0px' }, h('span', { class: 'rivox-code-template-starter' }, '> '), h('span', { class: 'rivox-code-template-white' }, 'rivox 0.1.0(Candy Explosion)'))), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'RivoX_Everywhere' }, 'Folder Selection'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'Before creating a project, you need to specify the folder where the RivoX project will be created. \r\n                To do this, write in the terminal window:'), h('div', { class: 'rivox-block-section-container' }, h('div', { class: 'rivox-block-section-header' }, h('p', { class: 'rivox-block-section-title' }, 'Terminal: cd command')), h('hr', { class: 'rivox-block-section-divider' }), h('div', { class: 'rivox-block-section-content', gap: '0px' }, h('span', { class: 'rivox-code-template-starter' }, '> '), h('span', { class: 'rivox-code-template-warning' }, 'cd'), h('span', { class: 'rivox-code-template-white' }, 'MyNewApp'))), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'This is required so that when RivoX starts creating a project, \r\n                the command prompt correctly transmits the path to the folder \r\n                where you want to create the project.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'RivoX_Everywhere' }, 'Create Project'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'After checking that RivoX has been correctly installed in the system and selecting \r\n                the destination folder,\r\n                the following command will create a project from the template:'), h('div', { class: 'rivox-block-section-container' }, h('div', { class: 'rivox-block-section-header' }, h('p', { class: 'rivox-block-section-title' }, 'Terminal: CreateProject')), h('hr', { class: 'rivox-block-section-divider' }), h('div', { class: 'rivox-block-section-content', gap: '0px' }, h('span', { class: 'rivox-code-template-starter' }, '> '), h('span', { class: 'rivox-code-template-warning' }, 'rivox '), h('span', { class: 'rivox-code-template-white' }, 'create-project MyFirstApp'))), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'The command is quite simple, it has only one argument.\r\n                In it, you specify the name of the new project.'), h(TipBlock, { keyword: 'Important:', mainText: ' If a project with the same name already exists, RivoX will not overwrite it. The compiler will display an error instead.' }), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'RivoX_Everywhere' }, 'Project Structure'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'After the successful creation of the project, \r\n                a project will appear in the folder that you specified, \r\n                which will have the following structure:'), h('div', { class: 'rivox-app-project-structure-container' }, h('div', { class: 'rivox-app-project-structure-header' }, h('p', { class: 'rivox-block-section-title' }, 'MyFirstApp folder structure')), h('hr', { class: 'rivox-app-project-structure-divider' }), h('div', { class: 'rivox-app-project-structure-content', gap: '0px' }, h('div', { class: 'rivox-app-project-structure-structure-tree' }, h('p', { class: 'rivox-app-project-structure-folder rivox-app-project-structure-indent-0' }, 'MyFirstApp/'), h('p', { class: 'rivox-app-project-structure-folder rivox-app-project-structure-indent-1' }, '├── content/'), h('p', { class: 'rivox-app-project-structure-file rivox-app-project-structure-indent-2' }, '├── favicon.png'), h('p', { class: 'rivox-app-project-structure-file rivox-app-project-structure-indent-2' }, '├── index.html'), h('p', { class: 'rivox-app-project-structure-file rivox-app-project-structure-indent-2' }, '├── index.js'), h('p', { class: 'rivox-app-project-structure-file rivox-app-project-structure-indent-2' }, '├── index.rvx'), h('p', { class: 'rivox-app-project-structure-file rivox-app-project-structure-indent-1' }, '├── default.json')))), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'Below is a description of each generated project file:'), h(SharedTable, { tableHeadContent: [{ name: 'Name', type: 'Type', description: 'description' }], tableBodyContent: [{ name: 'MyFirstApp', type: 'Folder', description: 'Root folder of Application' }, { name: 'content', type: 'Folder', description: 'Folder containing all the content of the application' }, { name: 'index.html', type: 'File', description: 'Template of html' }, { name: 'index.js', type: 'File', description: 'Precompiled JavaScript file' }, { name: 'default.json', type: 'File', description: 'RivoX configuratin file, needs for launch and build Application. Contains meta-data of project' }] }), h('hr', { class: 'rivox-main-content-hr' }), h(TipBlock, { keyword: 'Congratulate:', mainText: ' Your project has been created and is ready for the first launch. Have Fun!.' }));
        }
        , onMount() {
        }
    };
}
CreateProject.toc = ['Create Your First Project', 'Verify the Installation', 'Folder Selection', 'Create Project', 'Project Structure'];
function ViewPage() {
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', {}, h('p', { class: 'rivox-content-navigation' }, 'RivoX > Documentation > RivoX Basics > ', h('span', { class: 'rivox-content-navigation-active' }, 'View')), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'View'), h('p', { class: 'rivox-main-content-updated-date' }, 'Last update: 26 Jule, 2026'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'The ', h('span', { class: 'rivox-keywork-highlighter' }, '@view'), ' section allows you to build a user interface.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'RivoX_Everywhere' }, 'What is a @view?'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'This is the main section of the entire RivoX DSL. \r\n                The order in which the markup was described in RivoX DSL is the order \r\n                in which it will be displayed after compilation.'), h(CodeSnippet, { title: 'Editor: Simple @view', codeString: '@view{p(color: \'green\'){\'Hello, World!\'}}' }), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'RivoX_Everywhere' }, 'Nesting of elements'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'RivoX supports any nesting of elements:'), h(CodeSnippet, { title: 'Editor: Nesting of elements', codeString: '@view {div(){p() {\'First Children\'}p() { \'Second Children\' }}}' }), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'In the example above, the div container contains two child elements of \'<p>\'.\r\n                ', h('br', {}), 'RivoX is not limited in the number of nested elements. \r\n                ', h('br', {}), 'The elements can be nested into each other as deeply as\r\n                necessary to build an interface.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'RivoX_Everywhere' }, 'Text nodes'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'If the element is not a void tag, you can embed a text node in it, for example:'), h(CodeSnippet, { title: 'Editor: Text nodes', codeString: '@view {p() {\'Hello, World!\'}}' }), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'In the example above, a text node was embedded in the paragraph element. \r\n                ', h('br', {}), h('span', { class: 'rvx-string' }, '\'Hello, World!\''), '. The compiler detects this at build time and\r\n                marks the node as static.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'RivoX_Everywhere' }, 'Built-in variables'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'If it is necessary to output the value of a variable, then the construction {} is used:'), h(CodeSnippet, { title: 'Editor: Built-in variables', codeString: '@view {p() {{staticVarInP /* <--- Its static variable with text \'Hello, World!\' */}}}' }), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'In this example, the text node becomes the value of the staticVarinP variable.\r\n                ', h('br', {}), '\r\n                String literals are written in quotation marks: ', h('span', { class: 'rvx-string' }, '\'Hello, World!\''), '\r\n                ', h('br', {}), '\r\n                And any expressions and variables should be enclosed in curly brackets: {userName}\r\n                ', h('br', {}), '\r\n                In addition to static variables in the ', h('span', { class: 'rivox-keywork-highlighter' }, '@view'), ' \r\n                section, it is allowed to use variables from the \r\n                ', h('span', { class: 'rivox-keywork-highlighter' }, '@script'), '\r\n                section, including reactive ones.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'RivoX_Everywhere' }, 'Conditional rendering'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'The ', h('span', { class: 'rivox-keywork-highlighter' }, '@view'), ' section allows you to embed conditional renderers and loops:'), h(CodeSnippet, { title: 'Editor: Conditional rendering', codeString: '@view{@for(item from items){p(color: \'red\'){\'Text below from items array\' {item}}}@if(isShow){ p(color: \'green\'){\'Text is rendering because isShow = true\'}}}' }), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'The ', h('span', { class: 'rivox-keywork-highlighter' }, '@if'), ' and ', h('span', { class: 'rivox-keywork-highlighter' }, '@for'), ' \r\n                constructs allow dynamic control of the page content. \r\n                You can learn more about them in the Control Flow section.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'RivoX_Everywhere' }, 'Components'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'As the application grows, the size of a single file can increase significantly.\r\n                ', h('br', {}), 'Components allow you to split the interface into independent parts, \r\n                reuse the code, and simplify project maintenance:'), h(CodeSnippet, { title: 'Editor: Components', codeString: '@view{Table();}' }), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'To call a component, you need to call him by name. \r\n                ', h('br', {}), 'The component name must be capitalized, which is how the compiler\r\n                understands that the component is being called here.'));
        }
        , onMount() {
        }
    };
}
ViewPage.toc = ['View', 'What is a @view?', 'Nesting of elements', 'Text nodes', 'Built-in variables', 'Conditional rendering', 'Components'];
function EventPage() {
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', {}, h('p', { class: 'rivox-content-navigation' }, 'RivoX > Documentation > RivoX Basics > ', h('span', { class: 'rivox-content-navigation-active' }, 'Event')), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'Events'), h('p', { class: 'rivox-main-content-updated-date' }, 'Last update: 26 Jule, 2026'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'Events allow you to execute JavaScript code in response to user actions, such as clicking a button, entering text, or moving the mouse.\r\n                ', h('br', {}), 'Events are passed to the element as attributes whose names begin with \'on\'.'), h(CodeSnippet, { title: 'Editor: onClick event', codeString: '@view{button(onClick: OnButtonClick){\'Click me\'}}' }), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'Event handlers'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'As a handler, you can pass a function declared inside the @script block.'), h(CodeSnippet, { title: 'Editor: onClick event', codeString: '@script{function OnButtonClick(){console.log(\'Button clicked\');}}@view{button(onClick: OnButtonClick){\'Click me\'}}' }), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'The @script section uses the full JavaScript language, \r\n                @view is directly friendly with it, \r\n                and therefore it is allowed to call functions directly \r\n                from the local @script section.'), h(TipBlock, { keyword: 'Important:', mainText: ' RivoX does not implement its own event system. Event handlers are attached to native DOM events generated by the browser.' }));
        }
        , onMount() {
        }
    };
}
EventPage.toc = ['Events', 'Event handlers'];
function ComponentCreating() {
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', {}, h('p', { class: 'rivox-content-navigation' }, 'RivoX > Documentation > Components > ', h('span', { class: 'rivox-content-navigation-active' }, 'Creating Components')), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'Create Component'), h('p', { class: 'rivox-main-content-updated-date' }, 'Last update: 26 Jule, 2026'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'The components were created to reuse frequent code and to separate the application logic.'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'The component is created in the .rvx file, but the component file must start with @component(\'name\'):'), h(CodeSnippet, { title: 'Editor: Declaration Component', codeString: '@component(\'Blog\'){@view{div(){\'its component\'}}}' }), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, '@component accepts only one argument, the component name.\r\n                ', h('br', {}), 'This is done so that there can be several components in one file that can be reused.\r\n                ', h('br', {}), 'When declaring more than one component in a file, it should be borne in mind that \r\n                they are completely isolated from each other, \r\n                and there is no direct interaction between them to the local scope of each other.'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'All components can have all the same sections as the main .rvx file.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'Component scope'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'The component handles the local scope for everything that is not declared in sections.\r\n                ', h('br', {}), 'When declaring a \'static\' variable it gets into the local scope of the component and there is no access to it from outside, except inside the component itself.'), h(CodeSnippet, { title: 'Editor: Local Scope', codeString: '@component(\'Blog\'){static stLocalScopeVariable = \'Its variable in local scope of component!\';@view{div(){{stLocalScopeVariable}}}}' }));
        }
        , onMount() {
        }
    };
}
ComponentCreating.toc = ['Create Component', 'Component scope'];
function ComponentProps() {
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', {}, h('p', { class: 'rivox-content-navigation' }, 'RivoX > Documentation > Components > ', h('span', { class: 'rivox-content-navigation-active' }, 'Component Properties')), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'Component Properties'), h('p', { class: 'rivox-main-content-updated-date' }, 'Last update: 26 Jule, 2026'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'all components support declaring props internally. in order to interact externally.'), h(CodeSnippet, { title: 'Editor: @props section', codeString: '@component(\'Blog\'){@props as blogProps {text: \'default text\'}@view{div(){p(){{blogProps.text}}}}}' }), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'The @props section has an overload in the form of an alias name, \r\n                if it is not specified manually, \r\n                then the alias for the props component automatically becomes \'props\''), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'Props can be passed to both the element body and attributes.'), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'Props Default Value'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'In the @props section, when a property is declared, it needs to specify a default value.'), h(CodeSnippet, { title: 'Editor: @props section', codeString: '@props as blogProps {text: \'default text\',\r\n    users: []}' }), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'If, when calling a component, data was not explicitly \r\n                passed to any of the declared props, then it is assigned a default value.'));
        }
        , onMount() {
        }
    };
}
ComponentProps.toc = ['Component Properties', 'Props Default Value'];
function ConditionalRendering() {
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', {}, h('p', { class: 'rivox-content-navigation' }, 'RivoX > Documentation > Control Flow > ', h('span', { class: 'rivox-content-navigation-active' }, 'Conditional Rendering')), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'Conditional Rendering'), h('p', { class: 'rivox-main-content-updated-date' }, 'Last update: 26 Jule, 2026'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'RivoX includes a conditional render that allows you to render lists through the @for section, thereby eliminating repeated code.'), h(CodeSnippet, { title: 'Editor: Conditional Rendering', codeString: '@component(\'ConditionalRendering\'){static isShow = true;@view{div(){@if(isShow) {p(){\'Its text is displyed!\'}}}}}' }), h('div', { class: 'rivox-block-section-container', padding: '24px', marginTop: '20px', color: 'white' }, h('p', { marginBottom: '10px' }, 'Result: '), h('p', {}, 'Its text is displyed!')), h('hr', { class: 'rivox-main-content-hr' }), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'Reactivity Variable'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'As a condition for @if, it is allowed to use reactive variables from the @script section.\r\n                ', h('br', {}), 'If the value is \'true\', the contents inside @if will be shown, but if \'false\', the contents of @if will be completely removed from the DOM.'), h(CodeSnippet, { title: 'Editor: Conditional Rendering via Reactivity variable', codeString: '@component(\'ConditionalRendering\'){@script{const isShow = Rivox.createState(true);}@view{div(){@if(isShow){p(){\'Its text is displyed!\'}}}}}' }), h('div', { class: 'rivox-block-section-container', padding: '24px', marginTop: '20px', color: 'white' }, h('p', { marginBottom: '10px' }, 'Result: '), h('p', {}, 'Its text is displyed!')));
        }
        , onMount() {
        }
    };
}
ConditionalRendering.toc = ['Conditional Rendering', 'Reactivity Variable'];
function LoopRendering() {
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', {}, h('p', { class: 'rivox-content-navigation' }, 'RivoX > Documentation > Control Flow > ', h('span', { class: 'rivox-content-navigation-active' }, 'loop Rendering')), h('p', { class: 'rivox-main-title-of-page', id: 'What_is_RivoX' }, 'loop Rendering'), h('p', { class: 'rivox-main-content-updated-date' }, 'Last update: 26 Jule, 2026'), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'RivoX includes a loop display feature that allows you to display lists through the @for section, thereby eliminating repetitive code.'), h(CodeSnippet, { title: 'Editor: Conditional Rendering', codeString: '@component(\'loop Rendering\'){static stArray = [\'red\',\'blue\',\'green\'];@view{@for(item from stArray){p(color: \'white\'){\'Color is: \'{item}}}}}' }), h('div', { class: 'rivox-block-section-container', padding: '24px', marginTop: '20px', color: 'white' }, h('p', { marginBottom: '10px' }, 'Result: '), Rivox.rvxForBlock(['red', 'blue', 'green'], (item, index) => [h('p', {}, 'Color is: ', item)])), h('p', { class: 'rivox-content-main-text rivox-mb-20 rivox-mt-30' }, 'The \'item\' variable that gets data from the variable on the right is \r\n                allowed to be used both in the body of the element and in the attributes of the element:'), h(CodeSnippet, { title: 'Editor: Conditional Rendering In Attributes', codeString: '@component(\'loop Renderingg\'){static stArray = [\'red\',\'blue\',\'green\'];@view{@for(item from stArray){p(color: item){\'Color is: \'{item}}}}}' }), h('div', { class: 'rivox-block-section-container', padding: '24px', marginTop: '20px', color: 'white' }, h('p', { marginBottom: '10px' }, 'Result: '), Rivox.rvxForBlock(['red', 'blue', 'green'], (item, index) => [h('p', { color: item }, 'Color is: ', item)])));
        }
        , onMount() {
        }
    };
}
LoopRendering.toc = ['loop Rendering'];
function SharedTable(tableProps) {
    tableProps = { tableHeadContent: [{}], tableBodyContent: [{}], ...tableProps };
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', {}, h('table', { class: 'rivox-app-sctructure-table' }, h('tr', {}, Rivox.rvxForBlock(tableProps.tableHeadContent, (item, index) => [h('th', { class: 'rivox-table-th' }, item.name), h('th', { class: 'rivox-table-th' }, item.type), h('th', { class: 'rivox-table-th' }, item.description)])), Rivox.rvxForBlock(tableProps.tableBodyContent, (item, index) => [h('tr', { class: 'rivox-table-tr' }, h('td', { class: 'rivox-table-td' }, item.name), h('td', { class: 'rivox-table-td' }, item.type), h('td', { class: 'rivox-table-td' }, item.description))])));
        }
        , onMount() {
        }
    };
}

function TipBlock(tipProps) {
    
    tipProps = { keyword: '', mainText: '', ...tipProps };
    return {
        type: 'component', setup() {
        }
        , render() {
            return h('div', { class: 'rivox-tip-block' }, h('p', {}, h('span', { fontWeight: 'bold' }, tipProps.keyword), tipProps.mainText));
        }
        , onMount() {
        }
    };
}

function render() {
    return [h('div', { class: 'rivox-sub-app-container' }, h(RivoxHeader, {}), h('div', { class: 'rivox-app-content-container' }, Rivox.rvxIfBlock(isShowProps, (item, index) => [h('aside', { class: 'rivox-sidebar' }, h(RivoxSideBar, {}))]), h('main', { class: 'rivox-docs-main', id: 'main-docs-container' }, h(currentPage, { color: 'red' })), Rivox.rvxIfBlock(isShowProps, (item, index) => [h('aside', { class: 'rivox-props', id: 'main-props-container' }, h(TableOfContent, { tocContent: currentTocContet }))])))];
}

const page = General;
const currentPage = Rivox.createState(page);
const currentTocContet = Rivox.createState(page.toc ? page.toc : []);

const isShowProps = Rivox.createState(page !== General);

/* Generate DOM when site is loaded */
const app = Rivox.mount(render());
document.getElementById('app').appendChild(app);
