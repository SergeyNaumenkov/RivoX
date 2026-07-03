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