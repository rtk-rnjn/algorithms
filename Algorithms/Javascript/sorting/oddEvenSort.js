const oddEvenSort = (arr) => {
    let sorted = false;
    while (!sorted) {
        sorted = true;
        for (let i = 1; i + 1 < arr.length; i += 2) {
            if (arr[i] > arr[i + 1]) {
                [arr[i], arr[i + 1]] = [arr[i + 1], arr[i]];
                sorted = false;
            }
        }
        for (let i = 0; i + 1 < arr.length; i += 2) {
            if (arr[i] > arr[i + 1]) {
                [arr[i], arr[i + 1]] = [arr[i + 1], arr[i]];
                sorted = false;
            }
        }
    }
    return arr;
};

console.log(oddEvenSort([5, 3, 2, 4, 1]));
