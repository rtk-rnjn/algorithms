class MRUCache {
    constructor (capacity) {
        if (!Number.isInteger(capacity) || capacity <= 0) throw new RangeError('capacity must be positive');
        this.capacity = capacity;
        this.values = new Map();
    }

    get (key) {
        if (!this.values.has(key)) return undefined;
        const value = this.values.get(key);
        this.values.delete(key);
        this.values.set(key, value);
        return value;
    }

    put (key, value) {
        this.values.delete(key);
        if (this.values.size === this.capacity) {
            const mostRecent = this.values.keys().next().value;
            this.values.delete(mostRecent);
        }
        this.values.set(key, value);
    }
}

const cache = new MRUCache(2);
cache.put('a', 1);
cache.put('b', 2);
cache.get('a');
cache.put('c', 3);
console.log(cache.get('b'));
