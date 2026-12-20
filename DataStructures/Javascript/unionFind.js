class UnionFind {
    constructor (size) {
        if (!Number.isInteger(size) || size < 0) throw new RangeError('size must be non-negative');
        this.parent = Array.from({ length: size }, (_, index) => index);
        this.rank = Array(size).fill(0);
        this.components = size;
    }

    find (item) {
        this.check(item);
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
        this.components--;
        return true;
    }

    connected (first, second) {
        return this.find(first) === this.find(second);
    }

    check (item) {
        if (!Number.isInteger(item) || item < 0 || item >= this.parent.length) {
            throw new RangeError('item out of range');
        }
    }
}

const groups = new UnionFind(5);
groups.union(0, 1);
console.log(groups.connected(0, 1), groups.components);
