class Queue {
    constructor (capacity) {
        if (!Number.isInteger(capacity) || capacity <= 0) throw new RangeError('capacity must be positive');
        this.items = Array(capacity);
        this.front = 0;
        this.count = 0;
    }

    enqueue (value) {
        if (this.count === this.items.length) throw new RangeError('queue is full');
        this.items[(this.front + this.count) % this.items.length] = value;
        this.count++;
    }

    dequeue () {
        if (this.count === 0) throw new RangeError('queue is empty');
        const value = this.items[this.front];
        this.items[this.front] = undefined;
        this.front = (this.front + 1) % this.items.length;
        this.count--;
        return value;
    }
}

const queue = new Queue(3);
queue.enqueue(5);
console.log(queue.dequeue());
