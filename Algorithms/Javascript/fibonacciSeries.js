const fibonacciSeries = (count) => {
    const values = [];
    let first = 0;
    let second = 1;
    for (let i = 0; i < count; i++) {
        values.push(first);
        [first, second] = [second, first + second];
    }
    return values;
};

console.log(fibonacciSeries(10));
