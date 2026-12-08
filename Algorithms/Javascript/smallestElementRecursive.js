const smallestElementRecursive = (values, index = 0) => {
    if (values.length === 0) throw new RangeError('values must not be empty');
    if (index === values.length - 1) return values[index];
    return Math.min(values[index], smallestElementRecursive(values, index + 1));
};

console.log(smallestElementRecursive([5, 2, 8, 1, 4]));
