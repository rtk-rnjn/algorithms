const nonCommonElements = (first, second) => {
    const left = [...first].sort((a, b) => a - b);
    const right = [...second].sort((a, b) => a - b);
    const result = [];
    let i = 0;
    let j = 0;
    while (i < left.length && j < right.length) {
        if (left[i] < right[j]) result.push(left[i++]);
        else if (left[i] > right[j]) result.push(right[j++]);
        else { i++; j++; }
    }
    return result.concat(left.slice(i), right.slice(j));
};

console.log(nonCommonElements([1, 2, 3, 4], [2, 4, 6]));
