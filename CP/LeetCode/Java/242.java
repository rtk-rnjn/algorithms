// 242. Valid Anagram

final class Solution {
    public boolean isAnagram(final String s, final String t) {
        if (s.length() != t.length()) {
            return false;
        }
        final int[] counts = new int[26];
        for (int i = 0; i < s.length(); i++) {
            counts[s.charAt(i) - 'a']++;
            counts[t.charAt(i) - 'a']--;
        }
        for (final int count : counts) {
            if (count != 0) {
                return false;
            }
        }
        return true;
    }
}
