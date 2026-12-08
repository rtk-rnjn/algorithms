const heapSort = (arr) => {
    const siftDown = (root, end) => {
        while (2 * root + 1 < end) {
            let child = 2 * root + 1;
            if (child + 1 < end && arr[child] < arr[child + 1]) child++;
            if (arr[root] >= arr[child]) return;
            [arr[root], arr[child]] = [arr[child], arr[root]];
            root = child;
        }
    };
    for (let root = Math.floor(arr.length / 2) - 1; root >= 0; root--) siftDown(root, arr.length);
    for (let end = arr.length - 1; end > 0; end--) {
        [arr[0], arr[end]] = [arr[end], arr[0]];
        siftDown(0, end);
    }
    return arr;
};

console.log(heapSort([4, 10, 3, 5, 1]));
