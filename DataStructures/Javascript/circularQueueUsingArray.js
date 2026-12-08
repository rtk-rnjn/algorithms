class CircularQueue {
    constructor (capacity) {
        if (!Number.isInteger(capacity) || capacity <= 0) throw new RangeError('capacity must be positive');
        this.items = Array(capacity);
        this.head = 0;
        this.size = 0;
    }

    enqueue (value) {
        if (this.size === this.items.length) throw new RangeError('queue is full');
        const rear = (this.head + this.size) % this.items.length;
        this.items[rear] = value;
        this.size++;
    }

    dequeue () {
        if (this.size === 0) throw new RangeError('queue is empty');
        const value = this.items[this.head];
        this.items[this.head] = undefined;
        this.head = (this.head + 1) % this.items.length;
        this.size--;
        return value;
    }
}

const queue = new CircularQueue(4);
queue.enqueue('first');
queue.enqueue('second');
console.log(queue.dequeue());
