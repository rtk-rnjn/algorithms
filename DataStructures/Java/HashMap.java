import java.util.ArrayList;

final class HashMapStructure {
    private final ArrayList<ArrayList<int[]>> buckets = new ArrayList<>();
    private int size;

    HashMapStructure(final int bucketCount) {
        if (bucketCount <= 0) {
            throw new IllegalArgumentException("bucket count must be positive");
        }
        for (int i = 0; i < bucketCount; i++) {
            buckets.add(new ArrayList<>());
        }
    }

    public void put(final int key, final int value) {
        final ArrayList<int[]> bucket = buckets.get(indexFor(key));
        for (int[] entry : bucket) {
            if (entry[0] == key) {
                entry[1] = value;
                return;
            }
        }
        bucket.add(new int[] {key, value});
        size++;
    }

    public int get(final int key) {
        for (int[] entry : buckets.get(indexFor(key))) {
            if (entry[0] == key) {
                return entry[1];
            }
        }
        throw new IllegalArgumentException("key not found");
    }

    public boolean remove(final int key) {
        final ArrayList<int[]> bucket = buckets.get(indexFor(key));
        for (int i = 0; i < bucket.size(); i++) {
            if (bucket.get(i)[0] == key) {
                bucket.remove(i);
                size--;
                return true;
            }
        }
        return false;
    }

    private int indexFor(final int key) {
        return Math.floorMod(key, buckets.size());
    }

    public int size() {
        return size;
    }

    public static void main(final String[] args) {
        final HashMapStructure values = new HashMapStructure(11);
        values.put(7, 42);
        System.out.println(values.get(7));
    }
}
