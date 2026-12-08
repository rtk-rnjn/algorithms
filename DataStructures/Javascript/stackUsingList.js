class Stack {
    constructor () {
        this.items = [];
    }

    push (value) {
        this.items.push(value);
    }

    pop () {
        if (this.items.length === 0) throw new RangeError('stack is empty');
        return this.items.pop();
    }

    peek () {
        if (this.items.length === 0) throw new RangeError('stack is empty');
        return this.items[this.items.length - 1];
    }
}

const stack = new Stack();
stack.push(3);
console.log(stack.pop());
