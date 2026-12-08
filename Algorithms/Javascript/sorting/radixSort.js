const radixNonnegative = (values) => {
    const max = Math.max(0, ...values);
    for (let place = 1; Math.floor(max / place) > 0; place *= 10) {
        const counts = Array(10).fill(0);
        const output = Array(values.length);
        values.forEach((value) => { counts[Math.floor(value / place) % 10]++; });
        for (let i = 1; i < 10; i++) counts[i] += counts[i - 1];
        for (let i = values.length - 1; i >= 0; i--) {
            const digit = Math.floor(values[i] / place) % 10;
            output[--counts[digit]] = values[i];
        }
        values.splice(0, values.length, ...output);
        if (place > max / 10) break;
    }
    return values;
};

const radixSort = (arr) => {
    const negative = radixNonnegative(arr.filter((value) => value < 0).map(Math.abs));
    const nonnegative = radixNonnegative(arr.filter((value) => value >= 0));
    return negative.reverse().map((value) => -value).concat(nonnegative);
};

console.log(radixSort([170, -45, 75, -90, 802, 24, 2, 66]));
