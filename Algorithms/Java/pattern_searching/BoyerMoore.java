import java.util.HashMap;
import java.util.Map;

final class BoyerMoore {
    public static int search(final String text, final String pattern) {
        if (pattern.isEmpty()) {
            return 0;
        }
        final Map<Character, Integer> lastOccurrence = new HashMap<>();
        for (int i = 0; i < pattern.length(); i++) {
            lastOccurrence.put(pattern.charAt(i), i);
        }
        int start = 0;
        while (start + pattern.length() <= text.length()) {
            int index = pattern.length() - 1;
            while (index >= 0 && pattern.charAt(index) == text.charAt(start + index)) {
                index--;
            }
            if (index < 0) {
                return start;
            }
            final int previous = lastOccurrence.getOrDefault(text.charAt(start + index), -1);
            start += Math.max(1, index - previous);
        }
        return -1;
    }

    public static void main(final String[] args) {
        System.out.println(search("HERE IS A SIMPLE EXAMPLE", "EXAMPLE"));
    }
}
