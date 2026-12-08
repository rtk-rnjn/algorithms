import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

final class Solution {
    public List<List<String>> groupAnagrams(final String[] words) {
        final Map<String, List<String>> groups = new HashMap<>();
        for (String word : words) {
            final char[] letters = word.toCharArray();
            Arrays.sort(letters);
            groups.computeIfAbsent(new String(letters), key -> new ArrayList<>()).add(word);
        }
        return new ArrayList<>(groups.values());
    }
}
