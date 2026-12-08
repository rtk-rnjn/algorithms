class Vector {
    constructor (capacity = 4) {
        if (!Number.isInteger(capacity) || capacity <= 0) throw new RangeError('capacity must be positive');
        this.capacity = capacity;
        this.length = 0;
        this.items = Array(capacity);
    }

    append (value) {
        if (this.length === this.capacity) {
            this.capacity *= 2;
            this.items.length = this.capacity;
        }
        this.items[this.length++] = value;
    }

    get (index) {
        if (index < 0 || index >= this.length) throw new RangeError('index out of range');
        return this.items[index];
    }
}

const vector = new Vector();
for (let value = 0; value < 6; value++) vector.append(value);
console.log(vector.get(5));
