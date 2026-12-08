class Node {
    constructor (value) {
        this.value = value;
        this.next = null;
    }
}

class Queue {
    constructor () {
        this.front = null;
        this.rear = null;
        this.length = 0;
    }

    enqueue (value) {
        const node = new Node(value);
        if (this.rear === null) this.front = node;
        else this.rear.next = node;
        this.rear = node;
        this.length++;
    }

    dequeue () {
        if (this.front === null) throw new RangeError('queue is empty');
        const value = this.front.value;
        this.front = this.front.next;
        if (this.front === null) this.rear = null;
        this.length--;
        return value;
    }
}

const queue = new Queue();
queue.enqueue('first');
queue.enqueue('second');
console.log(queue.dequeue());
