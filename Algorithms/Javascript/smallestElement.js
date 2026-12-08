const smallestElement = (values) => {
    if (values.length === 0) throw new RangeError('values must not be empty');
    return values.reduce((smallest, value) => Math.min(smallest, value));
};

console.log(smallestElement([5, 2, 8, 1, 4]));
