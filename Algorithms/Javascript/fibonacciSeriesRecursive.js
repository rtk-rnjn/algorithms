const fibonacciSeriesRecursive = (count) => {
    const build = (index, first, second) => {
        if (index === count) return [];
        return [first, ...build(index + 1, second, first + second)];
    };
    return build(0, 0, 1);
};

console.log(fibonacciSeriesRecursive(10));
