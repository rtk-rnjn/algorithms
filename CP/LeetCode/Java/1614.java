final class Solution {
    public int maxDepth(final String value) {
        int depth = 0;
        int maximum = 0;
        for (int i = 0; i < value.length(); i++) {
            if (value.charAt(i) == '(') {
                depth++;
                maximum = Math.max(maximum, depth);
            } else if (value.charAt(i) == ')') {
                depth--;
            }
        }
        return maximum;
    }
}
