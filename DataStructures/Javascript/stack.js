class Stack {
    constructor () {
        this.items = [];
    }

    push (value) {
        this.items.push(value);
    }

    pop () {
        if (this.isEmpty()) throw new RangeError('stack is empty');
        return this.items.pop();
    }

    peek () {
        if (this.isEmpty()) throw new RangeError('stack is empty');
        return this.items[this.items.length - 1];
    }

    isEmpty () {
        return this.items.length === 0;
    }
}

const stack = new Stack();
stack.push(1);
stack.push(2);
console.log(stack.pop());
