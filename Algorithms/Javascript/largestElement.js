const largestElement = (values) => {
    if (values.length === 0) throw new RangeError('values must not be empty');
    return values.reduce((largest, value) => Math.max(largest, value));
};

console.log(largestElement([-1, -11, 5, 6, 7, 9]));
