function floydWarshall (distances) {
    const size = distances.length;
    if (distances.some((row) => row.length !== size)) throw new TypeError('distance matrix must be square');
    const result = distances.map((row) => row.slice());
    for (let middle = 0; middle < size; middle++) {
        for (let start = 0; start < size; start++) {
            if (result[start][middle] === Infinity) continue;
            for (let end = 0; end < size; end++) {
                if (result[middle][end] === Infinity) continue;
                result[start][end] = Math.min(result[start][end], result[start][middle] + result[middle][end]);
            }
        }
    }
    return {
        distances: result,
        hasNoNegativeCycle: result.every((row, index) => row[index] >= 0)
    };
}

console.log(floydWarshall([[0, 3, Infinity], [Infinity, 0, 2], [1, Infinity, 0]]).distances);
