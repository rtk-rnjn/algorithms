class HashSet {
    constructor (bucketCount = 17) {
        if (!Number.isInteger(bucketCount) || bucketCount <= 0) throw new RangeError('bucket count must be positive');
        this.buckets = Array.from({ length: bucketCount }, () => []);
        this.length = 0;
    }

    hash (value) {
        const text = String(value);
        let hash = 0;
        for (const character of text) hash = (hash * 31 + character.charCodeAt(0)) >>> 0;
        return hash % this.buckets.length;
    }

    add (value) {
        const bucket = this.buckets[this.hash(value)];
        if (bucket.includes(value)) return false;
        bucket.push(value);
        this.length++;
        return true;
    }

    has (value) {
        return this.buckets[this.hash(value)].includes(value);
    }

    delete (value) {
        const bucket = this.buckets[this.hash(value)];
        const index = bucket.indexOf(value);
        if (index === -1) return false;
        bucket.splice(index, 1);
        this.length--;
        return true;
    }
}

const values = new HashSet();
values.add(7);
console.log(values.has(7));
