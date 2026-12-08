final class Solution {
    public boolean exist(final char[][] board, final String word) {
        for (int row = 0; row < board.length; row++) {
            for (int column = 0; column < board[row].length; column++) {
                if (search(board, word, 0, row, column)) {
                    return true;
                }
            }
        }
        return false;
    }

    private boolean search(
        final char[][] board,
        final String word,
        final int index,
        final int row,
        final int column
    ) {
        if (index == word.length()) {
            return true;
        }
        if (row < 0 || row >= board.length || column < 0 || column >= board[0].length
            || board[row][column] != word.charAt(index)) {
            return false;
        }
        final char value = board[row][column];
        board[row][column] = '\0';
        final boolean found = search(board, word, index + 1, row + 1, column)
            || search(board, word, index + 1, row - 1, column)
            || search(board, word, index + 1, row, column + 1)
            || search(board, word, index + 1, row, column - 1);
        board[row][column] = value;
        return found;
    }
}
