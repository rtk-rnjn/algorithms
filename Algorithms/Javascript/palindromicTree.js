class PalindromicTree {
    constructor (text = '') {
        this.text = [];
        this.lengths = [-1, 0];
        this.links = [0, 0];
        this.edges = [new Map(), new Map()];
        this.ends = [-1, -1];
        this.last = 1;
        this.longestNode = 1;
        for (const character of text) this.add(character);
    }

    add (character) {
        if (Array.from(character).length !== 1) throw new TypeError('add expects one character');
        const position = this.text.length;
        this.text.push(character);
        let current = this.last;
        while (position - 1 - this.lengths[current] < 0
            || this.text[position - 1 - this.lengths[current]] !== character) {
            current = this.links[current];
        }

        if (this.edges[current].has(character)) {
            this.last = this.edges[current].get(character);
            return;
        }

        const node = this.lengths.length;
        this.lengths.push(this.lengths[current] + 2);
        this.links.push(1);
        this.edges.push(new Map());
        this.ends.push(position);
        this.edges[current].set(character, node);

        if (this.lengths[node] > 1) {
            let suffix = this.links[current];
            while (position - 1 - this.lengths[suffix] < 0
                || this.text[position - 1 - this.lengths[suffix]] !== character) {
                suffix = this.links[suffix];
            }
            this.links[node] = this.edges[suffix].get(character);
        }
        this.last = node;
        if (this.lengths[node] > this.lengths[this.longestNode]) this.longestNode = node;
    }

    get distinctCount () {
        return this.lengths.length - 2;
    }

    get longestPalindrome () {
        const length = this.lengths[this.longestNode];
        const end = this.ends[this.longestNode];
        return this.text.slice(end - length + 1, end + 1).join('');
    }

    get palindromes () {
        return this.lengths.slice(2).map((length, index) => {
            const end = this.ends[index + 2];
            return this.text.slice(end - length + 1, end + 1).join('');
        });
    }
}

const tree = new PalindromicTree('ababa');
console.log(tree.distinctCount, tree.longestPalindrome, tree.palindromes);
