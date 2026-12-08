final class Solution {
    public void rotate(final int[][] matrix) {
        final int size = matrix.length;
        for (int row = 0; row < size; row++) {
            for (int column = row + 1; column < size; column++) {
                final int temporary = matrix[row][column];
                matrix[row][column] = matrix[column][row];
                matrix[column][row] = temporary;
            }
        }
        for (int[] row : matrix) {
            for (int left = 0, right = size - 1; left < right; left++, right--) {
                final int temporary = row[left];
                row[left] = row[right];
                row[right] = temporary;
            }
        }
    }
}
