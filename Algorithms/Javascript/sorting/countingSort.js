const countingSort = (arr) => {
    if (arr.length === 0) return arr;
    const min = Math.min(...arr);
    const max = Math.max(...arr);
    const counts = Array(max - min + 1).fill(0);
    arr.forEach((value) => { counts[value - min]++; });
    let index = 0;
    counts.forEach((count, offset) => {
        for (let i = 0; i < count; i++) arr[index++] = offset + min;
    });
    return arr;
};

console.log(countingSort([4, -2, 2, 8, 3, 3, -1]));
