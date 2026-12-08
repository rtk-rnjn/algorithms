import java.util.LinkedHashMap;
import java.util.Map;

final class MRUCache {
    private final int capacity;
    private final LinkedHashMap<Integer, Integer> values = new LinkedHashMap<>(16, 0.75f, true);

    public MRUCache(final int maximumSize) {
        if (maximumSize <= 0) {
            throw new IllegalArgumentException("capacity must be positive");
        }
        capacity = maximumSize;
    }

    public Integer get(final int key) {
        return values.get(key);
    }

    public void put(final int key, final int value) {
        if (values.containsKey(key)) {
            values.put(key, value);
            return;
        }
        if (values.size() == capacity) {
            int mostRecentKey = 0;
            for (Map.Entry<Integer, Integer> entry : values.entrySet()) {
                mostRecentKey = entry.getKey();
            }
            values.remove(mostRecentKey);
        }
        values.put(key, value);
    }

    public static void main(final String[] args) {
        final MRUCache cache = new MRUCache(2);
        cache.put(1, 1);
        cache.put(2, 2);
        cache.get(1);
        cache.put(3, 3);
        System.out.println(cache.get(1));
    }
}
