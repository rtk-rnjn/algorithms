const linearSearchRecursive = (arr, target, index = 0) => {
    if (index === arr.length) return -1;
    if (arr[index] === target) return index;
    return linearSearchRecursive(arr, target, index + 1);
};

console.log(linearSearchRecursive([2, 4, 6, 8], 6));
