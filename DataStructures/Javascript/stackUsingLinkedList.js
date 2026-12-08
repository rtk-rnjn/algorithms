class Node {
    constructor (value, next = null) {
        this.value = value;
        this.next = next;
    }
}

class Stack {
    constructor () {
        this.top = null;
        this.length = 0;
    }

    push (value) {
        this.top = new Node(value, this.top);
        this.length++;
    }

    pop () {
        if (this.top === null) throw new RangeError('stack is empty');
        const value = this.top.value;
        this.top = this.top.next;
        this.length--;
        return value;
    }

    peek () {
        if (this.top === null) throw new RangeError('stack is empty');
        return this.top.value;
    }
}

const stack = new Stack();
stack.push(3);
stack.push(4);
console.log(stack.pop());
