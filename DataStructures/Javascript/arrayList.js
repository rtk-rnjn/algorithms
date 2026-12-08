class ArrayList {
    constructor () {
        this.items = [];
    }

    append (value) {
        this.items.push(value);
    }

    insert (index, value) {
        if (index < 0 || index > this.items.length) throw new RangeError('index out of range');
        this.items.splice(index, 0, value);
    }

    remove (index) {
        if (index < 0 || index >= this.items.length) throw new RangeError('index out of range');
        return this.items.splice(index, 1)[0];
    }

    get (index) {
        if (index < 0 || index >= this.items.length) throw new RangeError('index out of range');
        return this.items[index];
    }

    size () {
        return this.items.length;
    }
}

const values = new ArrayList();
values.append(10);
values.insert(0, 5);
console.log(values.items);
