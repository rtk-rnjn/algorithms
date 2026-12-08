import java.util.ArrayList;
import java.util.List;

final class Solution {
    public List<List<String>> solveNQueens(final int size) {
        final List<List<String>> result = new ArrayList<>();
        placeQueen(size, 0, new int[size], result);
        return result;
    }

    private void placeQueen(
        final int size,
        final int row,
        final int[] columns,
        final List<List<String>> result
    ) {
        if (row == size) {
            final List<String> board = new ArrayList<>();
            for (int column : columns) {
                final char[] line = new char[size];
                java.util.Arrays.fill(line, '.');
                line[column] = 'Q';
                board.add(new String(line));
            }
            result.add(board);
            return;
        }
        for (int column = 0; column < size; column++) {
            boolean safe = true;
            for (int previous = 0; previous < row; previous++) {
                if (columns[previous] == column
                    || Math.abs(columns[previous] - column) == row - previous) {
                    safe = false;
                    break;
                }
            }
            if (safe) {
                columns[row] = column;
                placeQueen(size, row + 1, columns, result);
            }
        }
    }
}
