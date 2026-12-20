class Node {
    constructor () {
        this.children = new Map();
        this.terminal = false;
    }
}

class Trie {
    constructor () {
        this.root = new Node();
    }

    insert (word) {
        let node = this.root;
        for (const character of word) {
            if (!node.children.has(character)) node.children.set(character, new Node());
            node = node.children.get(character);
        }
        node.terminal = true;
    }

    search (word) {
        const node = this.find(word);
        return node !== null && node.terminal;
    }

    startsWith (prefix) {
        return this.find(prefix) !== null;
    }

    find (text) {
        let node = this.root;
        for (const character of text) {
            node = node.children.get(character);
            if (node === undefined) return null;
        }
        return node;
    }
}

const trie = new Trie();
trie.insert('tree');
console.log(trie.search('tree'), trie.startsWith('tr'));
