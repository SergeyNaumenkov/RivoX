import { h, Rivox } from './modules/Rivox/index.js'

function render() {
return [h('div',{class: 'rivox-subapp-container'},h('div',{class: 'rivox-header-container'},h('p',{class: 'rivox-todoapp-main-title'},'My Tasks'),h('p',{class: 'rivox-todoapp-main-subtitle-text'},'Keep track of what to be done')),h('div',{class: 'rivox-todoapp-midle-container'},h('div',{class: 'rivox-todoapp-input-container'},h('input',{placeholder: 'Add a new task...',class: 'rivox-todoapp-input',value: inputTaskText,onInput: CollectTextFromInput}),h('button',{class: 'rivox-todoapp-add-task-button',onClick: AddNewTask},'Add')),h('div',{class: 'rivox-todoapp-tab-container'},h('p',{class: 'rivox-todoapp-tab-item rivox-tab-active'},'All'),h('p',{class: 'rivox-todoapp-tab-item'},'Active'),h('p',{class: 'rivox-todoapp-tab-item'},'Completed'))),Rivox.rvxIfBlock(() => isTaskSelected,(item,index) => [h('p',{},'Task Action: '),h('div',{class: 'rivox-todoapp-action-task-container'},h('button',{class: 'rivox-todoapp-action-task-button',onClick: RemoveFromAction},'Delete'),h('button',{class: 'rivox-todoapp-action-task-button',onClick: MarkAsDone},'Mark as done'))],() => []),h('div',{class: 'rivox-todoapp-tasks-list'},Rivox.rvxIfBlock(() => (allTasks.length===0),(item,index) => [h('p',{},'No Tasks Yet :(')],() => [Rivox.rvxForBlock(allTasks,(item,index) => [h('div',{class: GetTaskClass(index),onClick: () => mSelectTask(index)},h('div',{class: 'rivox-todoapp-content'},h('p',{class: 'rivox-todoapp-title-of-task'},() => item.task),h('p',{class: 'rivox-todoapp-date-of-task'},() => item.date),h('p',{class: 'rivox-todoapp-date-of-task'},'Done: ',() => item.isDone)),h('button',{class: 'rivox-todoapp-delete-task',onClick: () => DeleteTask(index)},'×'))])])),h('div',{},h('p',{},() => allTasks.length,' tasks remaining')))];
}

    // Reactivity text variable for tracking text in input field
    const inputTaskText = Rivox.newString('');

    // 
    const isTaskSelected = Rivox.newBoolean(false);

    // All tasks
    const allTasks = Rivox.newArray([
            {date: 'today', task: 'task 1', isDone: false},
            {date: 'today', task: 'task 2', isDone: false},
    ]);

    /* 
        Delete task by index, which is passed from @for loop
     */
    function DeleteTask(index){

        // uses custom native function
        // for remove item in array
        // by index getted from @for
        allTasks.removeAt(index);
    }

    /* 
        Add new task to the list
     */
    function AddNewTask(){
        const text = inputTaskText.get();
        if(text === ''){
            return;
        }

        console.log('input value: ', text);

        allTasks.push(
            {
                date: 'today',
                task: text
            }
        );

        inputTaskText.set('');
    }

    /* 
        Collect text from input field and set it to reactive variable
     */
    function CollectTextFromInput(event){
        inputTaskText.set(event.target.value);
    }

    /* 
        Select task
     */
     let lastSelectedTask = null;
     const lastSelectedIndex = Rivox.newNumber(-1);
     function mSelectTask(index){
        const task = allTasks.at(index);

        if(lastSelectedTask === task){
            isTaskSelected.set(false);
            lastSelectedTask = null;
            return;
        }

        lastSelectedTask = task;
        lastSelectedIndex.set(index);
        isTaskSelected.set(true);
     }

     function ForceResetSelection(){
        lastSelectedTask = null;
        lastSelectedIndex.set(-1);
        isTaskSelected.set(false);

     }

     function RemoveFromAction(){
        if(lastSelectedIndex.get() === -1)
            return

        allTasks.removeAt(lastSelectedIndex.get());
        ForceResetSelection();
     }

     function MarkAsDone() {
        if(lastSelectedIndex.get() === -1)
            return

        allTasks[lastSelectedIndex.get()].isDone = true;
        ForceResetSelection();
     }

     const GetTaskClass = (index) => {
         return lastSelectedIndex.get() === index
            ? "rivox-todoapp-todo selected"
            : "rivox-todoapp-todo";
     }

/* Generate DOM when site is loaded */
const app = Rivox.mount(render());
document.getElementById('app').appendChild(app);
