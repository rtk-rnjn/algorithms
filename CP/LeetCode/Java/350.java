import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

final class Solution {
    public int[] intersect(final int[] first, final int[] second) {
        final Map<Integer, Integer> counts = new HashMap<>();
        for (int value : first) {
            counts.put(value, counts.getOrDefault(value, 0) + 1);
        }
        final List<Integer> result = new ArrayList<>();
        for (int value : second) {
            final int count = counts.getOrDefault(value, 0);
            if (count > 0) {
                result.add(value);
                counts.put(value, count - 1);
            }
        }
        return result.stream().mapToInt(Integer::intValue).toArray();
    }
}
