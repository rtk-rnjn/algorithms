class DisjointSet {
    constructor (size) {
        this.parent = Array.from({ length: size }, (_, index) => index);
        this.rank = Array(size).fill(0);
    }

    find (item) {
        if (this.parent[item] !== item) this.parent[item] = this.find(this.parent[item]);
        return this.parent[item];
    }

    union (first, second) {
        let rootA = this.find(first);
        let rootB = this.find(second);
        if (rootA === rootB) return false;
        if (this.rank[rootA] < this.rank[rootB]) [rootA, rootB] = [rootB, rootA];
        this.parent[rootB] = rootA;
        if (this.rank[rootA] === this.rank[rootB]) this.rank[rootA]++;
        return true;
    }
}

function kruskal (vertices, edges) {
    if (!Number.isInteger(vertices) || vertices < 0) throw new RangeError('vertices must be non-negative');
    for (const [start, end] of edges) {
        if (!Number.isInteger(start) || !Number.isInteger(end) || start < 0 || start >= vertices || end < 0 || end >= vertices) {
            throw new RangeError('edge endpoint out of range');
        }
    }
    const sets = new DisjointSet(vertices);
    const selected = [];
    let totalWeight = 0;
    for (const edge of edges.slice().sort((first, second) => first[2] - second[2])) {
        if (sets.union(edge[0], edge[1])) {
            selected.push(edge);
            totalWeight += edge[2];
            if (selected.length === vertices - 1) break;
        }
    }
    return { totalWeight, edges: selected };
}

console.log(kruskal(4, [[0, 1, 4], [0, 2, 1], [1, 2, 2], [1, 3, 5], [2, 3, 3]]));
