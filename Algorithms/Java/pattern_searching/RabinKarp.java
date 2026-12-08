final class RabinKarp {
    private static final int BASE = 256;
    private static final int MODULUS = 101;

    public static int search(final String text, final String pattern) {
        final int length = pattern.length();
        if (length == 0) {
            return 0;
        }
        if (length > text.length()) {
            return -1;
        }
        int power = 1;
        int patternHash = 0;
        int windowHash = 0;
        for (int i = 0; i < length - 1; i++) {
            power = power * BASE % MODULUS;
        }
        for (int i = 0; i < length; i++) {
            patternHash = (BASE * patternHash + pattern.charAt(i)) % MODULUS;
            windowHash = (BASE * windowHash + text.charAt(i)) % MODULUS;
        }
        for (int start = 0; start + length <= text.length(); start++) {
            if (patternHash == windowHash && text.startsWith(pattern, start)) {
                return start;
            }
            if (start + length < text.length()) {
                windowHash = (BASE * (windowHash - text.charAt(start) * power)
                    + text.charAt(start + length)) % MODULUS;
                if (windowHash < 0) {
                    windowHash += MODULUS;
                }
            }
        }
        return -1;
    }

    public static void main(final String[] args) {
        System.out.println(search("GEEKS FOR GEEKS", "FOR"));
    }
}
