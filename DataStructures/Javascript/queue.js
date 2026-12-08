class Queue {
    constructor () {
        this.items = [];
        this.front = 0;
    }

    enqueue (value) {
        this.items.push(value);
    }

    dequeue () {
        if (this.isEmpty()) throw new RangeError('queue is empty');
        const value = this.items[this.front++];
        if (this.front > 32 && this.front * 2 >= this.items.length) {
            this.items = this.items.slice(this.front);
            this.front = 0;
        }
        return value;
    }

    isEmpty () {
        return this.front === this.items.length;
    }

    size () {
        return this.items.length - this.front;
    }
}

const queue = new Queue();
queue.enqueue(1);
queue.enqueue(2);
console.log(queue.dequeue());
