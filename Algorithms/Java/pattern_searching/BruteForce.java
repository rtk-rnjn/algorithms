final class BruteForce {
    public static int search(final String text, final String pattern) {
        if (pattern.isEmpty()) {
            return 0;
        }
        for (int start = 0; start + pattern.length() <= text.length(); start++) {
            if (text.startsWith(pattern, start)) {
                return start;
            }
        }
        return -1;
    }

    public static void main(final String[] args) {
        System.out.println(search("ABABDABACDABABCABAB", "ABABCABAB"));
    }
}
