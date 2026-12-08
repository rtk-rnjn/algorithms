final class Solution {
    public boolean isInterleave(final String first, final String second, final String target) {
        if (first.length() + second.length() != target.length()) {
            return false;
        }
        final boolean[][] possible = new boolean[first.length() + 1][second.length() + 1];
        possible[0][0] = true;
        for (int i = 0; i <= first.length(); i++) {
            for (int j = 0; j <= second.length(); j++) {
                final int index = i + j - 1;
                if (i > 0 && first.charAt(i - 1) == target.charAt(index)) {
                    possible[i][j] |= possible[i - 1][j];
                }
                if (j > 0 && second.charAt(j - 1) == target.charAt(index)) {
                    possible[i][j] |= possible[i][j - 1];
                }
            }
        }
        return possible[first.length()][second.length()];
    }
}
