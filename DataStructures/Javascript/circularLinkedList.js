class Node {
    constructor (value) {
        this.value = value;
        this.next = null;
    }
}

class CircularLinkedList {
    constructor () {
        this.tail = null;
        this.length = 0;
    }

    append (value) {
        const node = new Node(value);
        if (this.tail === null) {
            node.next = node;
        } else {
            node.next = this.tail.next;
            this.tail.next = node;
        }
        this.tail = node;
        this.length++;
    }

    remove (value) {
        if (this.tail === null) return false;
        let previous = this.tail;
        let current = this.tail.next;
        for (let i = 0; i < this.length; i++) {
            if (current.value === value) {
                if (this.length === 1) {
                    this.tail = null;
                } else {
                    previous.next = current.next;
                    if (current === this.tail) this.tail = previous;
                }
                this.length--;
                return true;
            }
            previous = current;
            current = current.next;
        }
        return false;
    }

    toArray () {
        const values = [];
        let current = this.tail === null ? null : this.tail.next;
        for (let i = 0; i < this.length; i++) {
            values.push(current.value);
            current = current.next;
        }
        return values;
    }
}

const list = new CircularLinkedList();
list.append(1);
list.append(2);
list.append(3);
console.log(list.toArray());
