class FenwickTree {
    constructor (values) {
        if (!Number.isInteger(values) && !Array.isArray(values)) throw new TypeError('expected values or size');
        if (Number.isInteger(values) && values < 0) throw new RangeError('size must be non-negative');
        if (Number.isInteger(values)) values = Array(values).fill(0);
        this.size = values.length;
        this.tree = Array(this.size + 1).fill(0);
        values.forEach((value, index) => this.add(index, value));
    }

    add (index, delta) {
        this.checkIndex(index);
        for (let i = index + 1; i <= this.size; i += i & -i) this.tree[i] += delta;
    }

    prefixSum (end) {
        if (!Number.isInteger(end) || end < 0 || end >= this.size) throw new RangeError('index out of range');
        let total = 0;
        for (let i = end + 1; i > 0; i -= i & -i) total += this.tree[i];
        return total;
    }

    rangeSum (start, end) {
        if (!Number.isInteger(start) || !Number.isInteger(end) || start < 0 || end < start || end >= this.size) {
            throw new RangeError('invalid query range');
        }
        return this.prefixSum(end) - (start ? this.prefixSum(start - 1) : 0);
    }

    checkIndex (index) {
        if (!Number.isInteger(index) || index < 0 || index >= this.size) throw new RangeError('index out of range');
    }
}

const tree = new FenwickTree([1, 2, 3, 4]);
console.log(tree.rangeSum(1, 3));
