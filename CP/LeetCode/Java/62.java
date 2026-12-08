final class Solution {
    public int uniquePaths(final int rows, final int columns) {
        final int[] paths = new int[columns];
        java.util.Arrays.fill(paths, 1);
        for (int row = 1; row < rows; row++) {
            for (int column = 1; column < columns; column++) {
                paths[column] += paths[column - 1];
            }
        }
        return paths[columns - 1];
    }
}
