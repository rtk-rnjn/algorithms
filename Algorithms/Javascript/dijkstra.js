function dijkstra (vertices, edges, source) {
    if (!Number.isInteger(vertices) || vertices < 1 || !Number.isInteger(source) || source < 0 || source >= vertices) {
        throw new RangeError('invalid vertex count or source');
    }
    const adjacency = Array.from({ length: vertices }, () => []);
    for (const [start, end, weight] of edges) {
        if (!Number.isInteger(start) || !Number.isInteger(end) || start < 0 || start >= vertices || end < 0 || end >= vertices) {
            throw new RangeError('edge endpoint out of range');
        }
        if (weight < 0) throw new RangeError('Dijkstra requires non-negative edge weights');
        adjacency[start].push([end, weight]);
    }

    const distances = Array(vertices).fill(Infinity);
    distances[source] = 0;
    const queue = [];
    const push = (item) => {
        queue.push(item);
        let child = queue.length - 1;
        while (child > 0) {
            const parent = Math.floor((child - 1) / 2);
            if (queue[parent][0] <= queue[child][0]) break;
            [queue[parent], queue[child]] = [queue[child], queue[parent]];
            child = parent;
        }
    };
    const pop = () => {
        const root = queue[0];
        const last = queue.pop();
        if (queue.length) {
            queue[0] = last;
            let parent = 0;
            while (2 * parent + 1 < queue.length) {
                let child = 2 * parent + 1;
                if (child + 1 < queue.length && queue[child + 1][0] < queue[child][0]) child++;
                if (queue[parent][0] <= queue[child][0]) break;
                [queue[parent], queue[child]] = [queue[child], queue[parent]];
                parent = child;
            }
        }
        return root;
    };
    push([0, source]);
    while (queue.length) {
        const [distance, vertex] = pop();
        if (distance !== distances[vertex]) continue;
        for (const [neighbor, weight] of adjacency[vertex]) {
            const candidate = distance + weight;
            if (candidate < distances[neighbor]) {
                distances[neighbor] = candidate;
                push([candidate, neighbor]);
            }
        }
    }
    return distances;
}

console.log(dijkstra(5, [[0, 1, 4], [0, 2, 1], [2, 1, 2], [1, 3, 1]], 0));
