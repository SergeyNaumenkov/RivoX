import { h, Rivox } from './modules/Rivox/index.js'

function render() {
return [h('div',{},h('h1',{},'RivoX Test'),h('button',{onClick: ToggleColors},'Show / Hide'),Rivox.rvxIfBlock(isShow,(item,index) => [h('div',{},h('p',{},'Available Colors:'),Rivox.rvxForBlock(colors,(item,index) => [h('p',{},item)]))]))];
}

  const isShow = Rivox.createState(true);

  const colors = [
    "Red",
    "Green",
    "Blue"
  ];

  function ToggleColors()
  {
    isShow.set(value => !value);
  }

/* Generate DOM when site is loaded */
const app = Rivox.mount(render());
document.getElementById('app').appendChild(app);
