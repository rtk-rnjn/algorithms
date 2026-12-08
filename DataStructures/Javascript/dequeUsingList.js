class Deque {
    constructor () {
        this.items = [];
    }

    addFront (value) {
        this.items.unshift(value);
    }

    addRear (value) {
        this.items.push(value);
    }

    removeFront () {
        if (this.items.length === 0) throw new RangeError('deque is empty');
        return this.items.shift();
    }

    removeRear () {
        if (this.items.length === 0) throw new RangeError('deque is empty');
        return this.items.pop();
    }

    isEmpty () {
        return this.items.length === 0;
    }
}

const deque = new Deque();
deque.addFront(2);
deque.addRear(3);
console.log(deque.removeFront());
