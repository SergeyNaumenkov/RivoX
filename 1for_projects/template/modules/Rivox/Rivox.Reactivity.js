/* 
    Reactivity
*/
export const Reactivity = {
    createState(initial) {
        // save value
        let value = initial;

        // Create 'state' function
        const state = function () {
            return value;
        }

        state.get = function () {
            return value;
        }

        // add set function for 'state'
        state.set = function (newValue) {
            
            let nextValue;

            if(typeof newValue === "function")
            {
                nextValue = newValue(value);
            }
            else 
            {
                nextValue = newValue;
            }
            
            if (Object.is(value, nextValue)) {
                return;
            }

            value = nextValue;

            state.subsribers.forEach(cb => {
                cb(value);
            });
        }

        // 
        state.subscribe = function (callback) {
            state.subsribers.push(callback);
        }

        state.subsribers = [];

        // special tag
        state.__rvx_state__ = true;

        return state;
    }
}

export const createState = Reactivity.createState;