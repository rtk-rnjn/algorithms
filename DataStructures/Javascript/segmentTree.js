class SegmentTree {
    constructor (values) {
        this.size = values.length;
        this.tree = Array(this.size ? 4 * this.size : 0).fill(0);
        if (this.size) this.build(values, 1, 0, this.size - 1);
    }

    build (values, node, left, right) {
        if (left === right) {
            this.tree[node] = values[left];
            return;
        }
        const middle = Math.floor((left + right) / 2);
        this.build(values, node * 2, left, middle);
        this.build(values, node * 2 + 1, middle + 1, right);
        this.tree[node] = this.tree[node * 2] + this.tree[node * 2 + 1];
    }

    update (index, value) {
        this.checkIndex(index);
        this.updateAt(1, 0, this.size - 1, index, value);
    }

    updateAt (node, left, right, index, value) {
        if (left === right) {
            this.tree[node] = value;
            return;
        }
        const middle = Math.floor((left + right) / 2);
        if (index <= middle) this.updateAt(node * 2, left, middle, index, value);
        else this.updateAt(node * 2 + 1, middle + 1, right, index, value);
        this.tree[node] = this.tree[node * 2] + this.tree[node * 2 + 1];
    }

    query (start, end) {
        if (start < 0 || end < start || end >= this.size) throw new RangeError('invalid query range');
        return this.queryRange(1, 0, this.size - 1, start, end);
    }

    queryRange (node, left, right, start, end) {
        if (start <= left && right <= end) return this.tree[node];
        const middle = Math.floor((left + right) / 2);
        let result = 0;
        if (start <= middle) result += this.queryRange(node * 2, left, middle, start, end);
        if (end > middle) result += this.queryRange(node * 2 + 1, middle + 1, right, start, end);
        return result;
    }

    checkIndex (index) {
        if (!Number.isInteger(index) || index < 0 || index >= this.size) throw new RangeError('index out of range');
    }
}

const tree = new SegmentTree([1, 2, 3, 4]);
console.log(tree.query(1, 3));
