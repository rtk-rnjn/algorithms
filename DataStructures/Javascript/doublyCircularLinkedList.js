class Node {
    constructor (value) {
        this.value = value;
        this.next = this;
        this.previous = this;
    }
}

class DoublyCircularLinkedList {
    constructor () {
        this.head = null;
        this.length = 0;
    }

    append (value) {
        const node = new Node(value);
        if (this.head === null) {
            this.head = node;
        } else {
            const tail = this.head.previous;
            node.next = this.head;
            node.previous = tail;
            tail.next = node;
            this.head.previous = node;
        }
        this.length++;
    }

    remove (value) {
        let current = this.head;
        for (let i = 0; i < this.length; i++) {
            if (current.value === value) {
                if (this.length === 1) {
                    this.head = null;
                } else {
                    current.previous.next = current.next;
                    current.next.previous = current.previous;
                    if (current === this.head) this.head = current.next;
                }
                this.length--;
                return true;
            }
            current = current.next;
        }
        return false;
    }

    toArray () {
        const values = [];
        let current = this.head;
        for (let i = 0; i < this.length; i++) {
            values.push(current.value);
            current = current.next;
        }
        return values;
    }
}

const list = new DoublyCircularLinkedList();
list.append(2);
list.append(4);
console.log(list.toArray());
