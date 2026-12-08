const secondLargest = (values) => {
    const unique = [...new Set(values)].sort((left, right) => right - left);
    if (unique.length < 2) throw new RangeError('two distinct values are required');
    return unique[1];
};

console.log(secondLargest([4, 5, 6, 7, 45, 8, 9, 8]));
