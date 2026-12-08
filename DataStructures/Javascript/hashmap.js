class HashMap {
    constructor (bucketCount = 17) {
        if (!Number.isInteger(bucketCount) || bucketCount <= 0) throw new RangeError('bucket count must be positive');
        this.buckets = Array.from({ length: bucketCount }, () => []);
        this.length = 0;
    }

    hash (key) {
        const text = String(key);
        let hash = 0;
        for (const character of text) hash = (hash * 31 + character.charCodeAt(0)) >>> 0;
        return hash % this.buckets.length;
    }

    put (key, value) {
        const bucket = this.buckets[this.hash(key)];
        const entry = bucket.find((item) => item[0] === key);
        if (entry !== undefined) {
            entry[1] = value;
            return;
        }
        bucket.push([key, value]);
        this.length++;
    }

    get (key) {
        const entry = this.buckets[this.hash(key)].find((item) => item[0] === key);
        return entry === undefined ? undefined : entry[1];
    }

    delete (key) {
        const bucket = this.buckets[this.hash(key)];
        const index = bucket.findIndex((item) => item[0] === key);
        if (index === -1) return false;
        bucket.splice(index, 1);
        this.length--;
        return true;
    }
}

const map = new HashMap();
map.put('answer', 42);
console.log(map.get('answer'));
