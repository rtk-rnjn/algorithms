class Node {
    constructor (value) {
        this.value = value;
        this.left = null;
        this.right = null;
    }
}

class BinarySearchTree {
    constructor () {
        this.root = null;
    }

    insert (value) {
        const node = new Node(value);
        if (this.root === null) {
            this.root = node;
            return;
        }
        let current = this.root;
        while (true) {
            if (value < current.value) {
                if (current.left === null) {
                    current.left = node;
                    return;
                }
                current = current.left;
            } else {
                if (current.right === null) {
                    current.right = node;
                    return;
                }
                current = current.right;
            }
        }
    }

    inOrder () {
        const values = [];
        const visit = (node) => {
            if (node === null) return;
            visit(node.left);
            values.push(node.value);
            visit(node.right);
        };
        visit(this.root);
        return values;
    }
}

const tree = new BinarySearchTree();
[5, 3, 7, 1, 4].forEach((value) => tree.insert(value));
console.log(tree.inOrder());
