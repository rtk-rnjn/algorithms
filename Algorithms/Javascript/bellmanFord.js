function bellmanFord (vertices, edges, source) {
    if (!Number.isInteger(vertices) || vertices < 1 || !Number.isInteger(source) || source < 0 || source >= vertices) {
        throw new RangeError('invalid vertex count or source');
    }
    for (const [start, end] of edges) {
        if (!Number.isInteger(start) || !Number.isInteger(end) || start < 0 || start >= vertices || end < 0 || end >= vertices) {
            throw new RangeError('edge endpoint out of range');
        }
    }
    const distances = Array(vertices).fill(Infinity);
    distances[source] = 0;
    for (let pass = 0; pass < vertices - 1; pass++) {
        let changed = false;
        for (const [start, end, weight] of edges) {
            if (distances[start] !== Infinity && distances[start] + weight < distances[end]) {
                distances[end] = distances[start] + weight;
                changed = true;
            }
        }
        if (!changed) break;
    }
    const hasNoNegativeCycle = !edges.some(([start, end, weight]) =>
        distances[start] !== Infinity && distances[start] + weight < distances[end]);
    return { distances, hasNoNegativeCycle };
}

console.log(bellmanFord(4, [[0, 1, 4], [0, 2, 5], [1, 2, -2], [2, 3, 3]], 0));
