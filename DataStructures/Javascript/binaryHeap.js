class BinaryHeap {
    constructor ({ minimum = true } = {}) {
        this.items = [];
        this.minimum = minimum;
    }

    before (first, second) {
        return this.minimum ? first < second : first > second;
    }

    push (value) {
        this.items.push(value);
        let child = this.items.length - 1;
        while (child > 0) {
            const parent = Math.floor((child - 1) / 2);
            if (!this.before(this.items[child], this.items[parent])) break;
            [this.items[child], this.items[parent]] = [this.items[parent], this.items[child]];
            child = parent;
        }
    }

    peek () {
        if (this.items.length === 0) throw new RangeError('heap is empty');
        return this.items[0];
    }

    pop () {
        if (this.items.length === 0) throw new RangeError('heap is empty');
        const root = this.items[0];
        const last = this.items.pop();
        if (this.items.length > 0) {
            this.items[0] = last;
            let parent = 0;
            while (2 * parent + 1 < this.items.length) {
                let child = 2 * parent + 1;
                const right = child + 1;
                if (right < this.items.length && this.before(this.items[right], this.items[child])) child = right;
                if (!this.before(this.items[child], this.items[parent])) break;
                [this.items[parent], this.items[child]] = [this.items[child], this.items[parent]];
                parent = child;
            }
        }
        return root;
    }

    get size () {
        return this.items.length;
    }
}

const heap = new BinaryHeap();
[5, 2, 8, 1].forEach((value) => heap.push(value));
console.log(Array.from({ length: heap.size }, () => heap.pop()));
