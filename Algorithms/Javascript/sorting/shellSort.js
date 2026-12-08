const shellSort = (arr) => {
    for (let gap = Math.floor(arr.length / 2); gap > 0; gap = Math.floor(gap / 2)) {
        for (let i = gap; i < arr.length; i++) {
            const value = arr[i];
            let j = i;
            while (j >= gap && arr[j - gap] > value) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = value;
        }
    }
    return arr;
};

console.log(shellSort([12, 34, 54, 2, 3]));
