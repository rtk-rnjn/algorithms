const isSorted = (values) => values.every((value, index) => index === 0 || values[index - 1] <= value);

const bogobogoSort = (values) => {
    while (!isSorted(values)) {
        for (let index = values.length - 1; index > 0; index--) {
            const other = Math.floor(Math.random() * (index + 1));
            [values[index], values[other]] = [values[other], values[index]];
        }
    }
    return values;
};

console.log(bogobogoSort([2, 1]));
