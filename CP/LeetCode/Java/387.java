final class Solution {
    public int firstUniqChar(final String value) {
        final int[] counts = new int[26];
        for (int i = 0; i < value.length(); i++) {
            counts[value.charAt(i) - 'a']++;
        }
        for (int i = 0; i < value.length(); i++) {
            if (counts[value.charAt(i) - 'a'] == 1) {
                return i;
            }
        }
        return -1;
    }
}
