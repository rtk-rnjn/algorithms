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
        if (this.root === null) {
            this.root = new Node(value);
            return;
        }
        let current = this.root;
        while (true) {
            if (value === current.value) return;
            const side = value < current.value ? 'left' : 'right';
            if (current[side] === null) {
                current[side] = new Node(value);
                return;
            }
            current = current[side];
        }
    }

    contains (value) {
        let current = this.root;
        while (current !== null) {
            if (value === current.value) return true;
            current = value < current.value ? current.left : current.right;
        }
        return false;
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
[5, 3, 7, 3].forEach((value) => tree.insert(value));
console.log(tree.inOrder());
