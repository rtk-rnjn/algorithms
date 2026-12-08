class Queue {
    constructor () {
        this.items = [];
    }

    enqueue (value) {
        this.items.push(value);
    }

    dequeue () {
        if (this.items.length === 0) throw new RangeError('queue is empty');
        return this.items.shift();
    }

    peek () {
        return this.items[0];
    }

    isEmpty () {
        return this.items.length === 0;
    }
}

const queue = new Queue();
queue.enqueue(1);
queue.enqueue(2);
console.log(queue.dequeue());
