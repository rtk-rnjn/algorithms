import java.util.ArrayList;

final class HashSetStructure {
    private final ArrayList<ArrayList<Integer>> buckets = new ArrayList<>();
    private int size;

    HashSetStructure(final int bucketCount) {
        if (bucketCount <= 0) {
            throw new IllegalArgumentException("bucket count must be positive");
        }
        for (int i = 0; i < bucketCount; i++) {
            buckets.add(new ArrayList<>());
        }
    }

    public boolean add(final int value) {
        final ArrayList<Integer> bucket = buckets.get(indexFor(value));
        if (bucket.contains(value)) {
            return false;
        }
        bucket.add(value);
        size++;
        return true;
    }

    public boolean contains(final int value) {
        return buckets.get(indexFor(value)).contains(value);
    }

    public boolean remove(final int value) {
        final boolean removed = buckets.get(indexFor(value)).remove(Integer.valueOf(value));
        if (removed) {
            size--;
        }
        return removed;
    }

    private int indexFor(final int value) {
        return Math.floorMod(value, buckets.size());
    }

    public int size() {
        return size;
    }

    public static void main(final String[] args) {
        final HashSetStructure values = new HashSetStructure(11);
        values.add(7);
        System.out.println(values.contains(7));
    }
}
