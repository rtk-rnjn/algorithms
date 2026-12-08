const replaceElement = (values, target, replacement) => {
    let replaced = 0;
    values.forEach((value, index) => {
        if (value === target) {
            values[index] = replacement;
            replaced++;
        }
    });
    return replaced;
};

const values = [1, 2, 3, 4, 3];
console.log(replaceElement(values, 3, 7), values);
