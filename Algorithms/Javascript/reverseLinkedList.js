class Node {
    constructor (value, next = null) {
        this.value = value;
        this.next = next;
    }
}

const reverseLinkedList = (head) => {
    let previous = null;
    let current = head;
    while (current !== null) {
        const following = current.next;
        current.next = previous;
        previous = current;
        current = following;
    }
    return previous;
};

const head = new Node(1, new Node(2, new Node(3)));
console.log(reverseLinkedList(head));
