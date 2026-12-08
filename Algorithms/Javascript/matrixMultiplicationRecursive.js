const matrixMultiplicationRecursive = (left, right) => {
    if (left.length === 0 || right.length === 0 || left[0].length !== right.length) {
        throw new RangeError('incompatible matrix dimensions');
    }
    const multiplyCell = (row, column, index) => {
        if (index === row.length) return 0;
        return row[index] * right[index][column] + multiplyCell(row, column, index + 1);
    };
    return left.map((row) => right[0].map((_, column) => multiplyCell(row, column, 0)));
};

console.log(matrixMultiplicationRecursive([[1, 2], [3, 4]], [[5, 6], [7, 8]]));
