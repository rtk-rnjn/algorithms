final class MatrixMultiplicationRecursive {
    public static int[][] multiply(final int[][] left, final int[][] right) {
        if (left.length == 0 || right.length == 0 || left[0].length != right.length) {
            throw new IllegalArgumentException("incompatible matrix dimensions");
        }
        final int[][] result = new int[left.length][right[0].length];
        for (int row = 0; row < left.length; row++) {
            for (int column = 0; column < right[0].length; column++) {
                result[row][column] = sumProducts(left[row], right, column, 0);
            }
        }
        return result;
    }

    private static int sumProducts(
        final int[] row,
        final int[][] right,
        final int column,
        final int index
    ) {
        if (index == row.length) {
            return 0;
        }
        return row[index] * right[index][column] + sumProducts(row, right, column, index + 1);
    }

    public static void main(final String[] args) {
        final int[][] result = multiply(new int[][] {{1, 2}, {3, 4}}, new int[][] {{5, 6}, {7, 8}});
        System.out.println(result[0][0]);
    }
}
