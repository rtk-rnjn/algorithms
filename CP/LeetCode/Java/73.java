final class Solution {
    public void setZeroes(final int[][] matrix) {
        final int rows = matrix.length;
        final int columns = matrix[0].length;
        boolean firstColumnZero = false;
        for (int row = 0; row < rows; row++) {
            if (matrix[row][0] == 0) {
                firstColumnZero = true;
            }
            for (int column = 1; column < columns; column++) {
                if (matrix[row][column] == 0) {
                    matrix[row][0] = 0;
                    matrix[0][column] = 0;
                }
            }
        }
        for (int row = rows - 1; row >= 0; row--) {
            for (int column = columns - 1; column > 0; column--) {
                if (matrix[row][0] == 0 || matrix[0][column] == 0) {
                    matrix[row][column] = 0;
                }
            }
            if (firstColumnZero) {
                matrix[row][0] = 0;
            }
        }
    }
}
