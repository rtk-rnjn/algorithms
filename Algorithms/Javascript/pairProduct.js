const pairProduct = (values, target) => {
    const pairs = [];
    for (let left = 0; left < values.length; left++) {
        for (let right = left + 1; right < values.length; right++) {
            if (values[left] * values[right] === target) pairs.push([values[left], values[right]]);
        }
    }
    return pairs;
};

console.log(pairProduct([1, 2, 3, 4, 5, 6], 6));
