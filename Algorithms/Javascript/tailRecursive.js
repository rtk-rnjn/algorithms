const factorialTailRecursive = (value, product = 1) => {
    if (value < 0) throw new RangeError('value must not be negative');
    if (value <= 1) return product;
    return factorialTailRecursive(value - 1, product * value);
};

console.log(factorialTailRecursive(5));
