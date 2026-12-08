const MIN_RUN = 32;

const insertionSortRange = (arr, start, end) => {
    for (let i = start + 1; i < end; i++) {
        const value = arr[i];
        let j = i;
        while (j > start && arr[j - 1] > value) {
            arr[j] = arr[j - 1];
            j--;
        }
        arr[j] = value;
    }
};

const timSort = (arr) => {
    for (let start = 0; start < arr.length; start += MIN_RUN) {
        insertionSortRange(arr, start, Math.min(start + MIN_RUN, arr.length));
    }
    for (let width = MIN_RUN; width < arr.length; width *= 2) {
        for (let left = 0; left < arr.length; left += 2 * width) {
            const middle = Math.min(left + width, arr.length);
            const right = Math.min(left + 2 * width, arr.length);
            if (middle < right) {
                const merged = [];
                let i = left;
                let j = middle;
                while (i < middle && j < right) merged.push(arr[i] <= arr[j] ? arr[i++] : arr[j++]);
                arr.splice(left, right - left, ...merged, ...arr.slice(i, middle), ...arr.slice(j, right));
            }
        }
    }
    return arr;
};

console.log(timSort([5, 21, 7, 23, 19, 2, 1, 9]));
