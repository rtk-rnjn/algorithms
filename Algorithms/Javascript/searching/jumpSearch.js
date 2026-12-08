const jumpSearch = (arr, target) => {
    if (arr.length === 0) return -1;
    const step = Math.floor(Math.sqrt(arr.length));
    let start = 0;
    let end = step;
    while (start < arr.length && arr[Math.min(end, arr.length) - 1] < target) {
        start = end;
        end += step;
    }
    for (let i = start; i < Math.min(end, arr.length); i++) {
        if (arr[i] === target) return i;
    }
    return -1;
};

console.log(jumpSearch([1, 3, 5, 7, 9, 11], 7));
