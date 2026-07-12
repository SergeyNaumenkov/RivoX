/*****************************************************************************
 * Copyright (c) 2026 Sergey Naumenkov
 *
 * File:	Templates.h
 * Date		Created: 12.07.2026
 * Author:  Sergey Naumenkov
 * License: MIT (see LICENSE file for details)
 *
 * Description:
 *		Files template
 *****************************************************************************/

#pragma once

#include <string>

namespace Rivox::ScaffoldTemplates
{
    static std::string htmlTemplate = R"(
<!DOCTYPE html>
<html lang="en">
<head >
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>2</title>

    <link rel="stylesheet" href="MainStyles.css">
</head>
<body>

    <div id="app">
    </div>
    
</body>
<script src="rivox.main.js"></script>
<script src="index.js"></script>
</html>
)";

    static  std::string rivoxSourceCodeTemplate = R"(
@view
{
    div()
    {
        p()
        {
            "hello world"
        }
    }
}
)";

    static   std::string rivoxCoreJSTemplate = R"(
class Watcher {
    constructor() {
        this.reactiveElements = [];
        this.values = {};
    }

    subscribe(key, reactiveData) {
        if (!this.reactiveElements[key]) {
            this.reactiveElements[key] = [];
        }

        this.reactiveElements[key].push(reactiveData);
    }

    setValue(key, initialValue) {
        this.values[key] = initialValue;
    }

    set(key, newValue) {
        this.values[key] = newValue;

        if (!this.reactiveElements[key]) {
            return;
        }

        for (const node of this.reactiveElements[key]) {
            if (node.type === 'display') {
                node.node.style.display = newValue ? 'block' : 'none';
            }
            else if (node.type === 'list') {
                console.log('rebuilding list', newValue);
                node.rebuild(newValue);
            }
            else {
                if (node.data !== newValue)
                    node.data = newValue;
            }
        }
    }

    getValue(key) {
        return this.values[key];
    }
}

const rvxWatcher = new Watcher();

function CreateDOM(dom) {
    if (!dom)
        return;

    if (typeof dom === 'string') {
        console.log('dom: ', dom);
        return document.createTextNode(dom);
    }

    if (dom.type === 'text') {
        return document.createTextNode(dom.value);
    }

    /* 
        When component is uncluded it is array
        Create fragment for this component and append all children to this fragment
    */
    if (Array.isArray(dom)) {
        const fragment = document.createDocumentFragment();

        console.log('Create Fragment: ', dom);

        dom.forEach(node => {
            const el = CreateDOM(node);
            if (el) {
                fragment.appendChild(el);
            }
        });

        return fragment;
    }

    if (dom.type === 'binding') {
        // Создаем текстовый узел с текущим значением из состояния
        const value = rvxWatcher.getValue(dom.key) || '';
        const textNode = document.createTextNode(value);

        rvxWatcher.subscribe(dom.key, textNode);

        return textNode;
    }

    const tagName = dom.tag;

    // Create element
    const el = document.createElement(tagName);

    if (dom.props) {
        for (const [key, value] of Object.entries(dom.props)) {
            if (el.style[key] !== undefined) {
                el.style[key] = dom.props[key];
            }
            else {
                el.setAttribute(key, dom.props[key]);
            }
        }
    }

    if (dom.type === "if") {
        const conditionKey = dom.condition;
        const isTrue = rvxWatcher.getValue(conditionKey) === true;

        const container = document.createElement('div');
        container.style.display = isTrue ? 'block' : 'none';

        dom.children.forEach(child => {
            const childEl = CreateDOM(child);
            if (childEl)
                container.appendChild(childEl);
        });

        console.log('el: ', container);

        rvxWatcher.subscribe(conditionKey, {
            type: "display",
            node: container,
            value: 'block'
        }); // чтобы потом менять display
        return container;
    }

    if (dom.type === "for") {
        const list = rvxWatcher.getValue(dom.list) || [];
        const container = document.createElement('div');

        const buildList = (items) => {
            container.innerHTML = '';
            items.forEach(item => {
                dom.children.forEach(child => {
                    rvxWatcher.setValue(dom.item, item);
                    const childEl = CreateDOM(child);
                    if (childEl) container.appendChild(childEl);
                });
            });
        };

        buildList(list);

        rvxWatcher.subscribe(dom.list, {
            type: 'list',
            rebuild: buildList
        });

        return container;
    }

    const childrens = dom.children || [];
    childrens.forEach(child => {
        const children = CreateDOM(child);
        if (children) {
            el.appendChild(children);
        }
    });

    return el;
}

const RVX = {
    newState: function (key, initialValue) {
        let value = initialValue;

        const getter = () => value;
        rvxWatcher.setValue(key, value);

        const setter = (newValue) => {
            value = newValue;
            rvxWatcher.set(key, newValue);
        };

        return [getter, setter];
    }
}
)";
}