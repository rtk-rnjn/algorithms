const reverseArray = (values) => {
    for (let left = 0, right = values.length - 1; left < right; left++, right--) {
        [values[left], values[right]] = [values[right], values[left]];
    }
    return values;
};

console.log(reverseArray([1, 2, 3, 4, 5]));
