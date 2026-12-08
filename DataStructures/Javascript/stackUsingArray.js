class Stack {
    constructor (capacity) {
        if (!Number.isInteger(capacity) || capacity <= 0) throw new RangeError('capacity must be positive');
        this.items = Array(capacity);
        this.size = 0;
    }

    push (value) {
        if (this.size === this.items.length) throw new RangeError('stack is full');
        this.items[this.size++] = value;
    }

    pop () {
        if (this.size === 0) throw new RangeError('stack is empty');
        const value = this.items[--this.size];
        this.items[this.size] = undefined;
        return value;
    }

    peek () {
        if (this.size === 0) throw new RangeError('stack is empty');
        return this.items[this.size - 1];
    }
}

const stack = new Stack(3);
stack.push(7);
console.log(stack.peek());
