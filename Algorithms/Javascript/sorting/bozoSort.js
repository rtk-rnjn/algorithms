const isSorted = (values) => values.every((value, index) => index === 0 || values[index - 1] <= value);

const bozoSort = (values) => {
    while (!isSorted(values)) {
        const left = Math.floor(Math.random() * values.length);
        const right = Math.floor(Math.random() * values.length);
        [values[left], values[right]] = [values[right], values[left]];
    }
    return values;
};

console.log(bozoSort([2, 1]));
