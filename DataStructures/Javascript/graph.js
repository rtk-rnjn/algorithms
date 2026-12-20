class Graph {
    constructor (vertices, { directed = false } = {}) {
        if (!Number.isInteger(vertices) || vertices < 0) throw new RangeError('vertices must be non-negative');
        this.adjacency = Array.from({ length: vertices }, () => []);
        this.directed = directed;
    }

    addEdge (source, destination, weight = 1) {
        this.checkVertex(source);
        this.checkVertex(destination);
        this.adjacency[source].push({ vertex: destination, weight });
        if (!this.directed) this.adjacency[destination].push({ vertex: source, weight });
    }

    neighbors (vertex) {
        this.checkVertex(vertex);
        return this.adjacency[vertex].map((edge) => ({ ...edge }));
    }

    breadthFirstSearch (start) {
        this.checkVertex(start);
        const visited = new Set([start]);
        const order = [];
        const queue = [start];
        for (let head = 0; head < queue.length; head++) {
            const vertex = queue[head];
            order.push(vertex);
            for (const { vertex: neighbor } of this.adjacency[vertex]) {
                if (!visited.has(neighbor)) {
                    visited.add(neighbor);
                    queue.push(neighbor);
                }
            }
        }
        return order;
    }

    checkVertex (vertex) {
        if (!Number.isInteger(vertex) || vertex < 0 || vertex >= this.adjacency.length) {
            throw new RangeError('vertex out of range');
        }
    }
}

const graph = new Graph(3);
graph.addEdge(0, 1, 4);
console.log(graph.breadthFirstSearch(0));
