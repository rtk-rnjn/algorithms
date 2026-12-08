class Node {
    constructor (value) {
        this.value = value;
        this.next = null;
        this.previous = null;
    }
}

class DoublyLinkedList {
    constructor () {
        this.head = null;
        this.tail = null;
    }

    append (value) {
        const node = new Node(value);
        if (this.tail === null) {
            this.head = node;
            this.tail = node;
        } else {
            node.previous = this.tail;
            this.tail.next = node;
            this.tail = node;
        }
    }

    remove (value) {
        let current = this.head;
        while (current !== null && current.value !== value) current = current.next;
        if (current === null) return false;
        if (current.previous === null) this.head = current.next;
        else current.previous.next = current.next;
        if (current.next === null) this.tail = current.previous;
        else current.next.previous = current.previous;
        return true;
    }

    toArray () {
        const values = [];
        for (let current = this.head; current !== null; current = current.next) values.push(current.value);
        return values;
    }
}

const list = new DoublyLinkedList();
list.append(1);
list.append(2);
console.log(list.toArray());
