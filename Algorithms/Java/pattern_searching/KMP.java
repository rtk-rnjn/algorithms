final class KMP {
    public static int search(final String text, final String pattern) {
        if (pattern.isEmpty()) {
            return 0;
        }
        final int[] prefix = new int[pattern.length()];
        for (int i = 1, matched = 0; i < pattern.length();) {
            if (pattern.charAt(i) == pattern.charAt(matched)) {
                prefix[i++] = ++matched;
            } else if (matched > 0) {
                matched = prefix[matched - 1];
            } else {
                i++;
            }
        }
        for (int i = 0, matched = 0; i < text.length();) {
            if (text.charAt(i) == pattern.charAt(matched)) {
                i++;
                if (++matched == pattern.length()) {
                    return i - matched;
                }
            } else if (matched > 0) {
                matched = prefix[matched - 1];
            } else {
                i++;
            }
        }
        return -1;
    }

    public static void main(final String[] args) {
        System.out.println(search("ABABDABACDABABCABAB", "ABABCABAB"));
    }
}
