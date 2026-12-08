#include <string>
#include <vector>

class Solution
{
    bool search(std::vector<std::vector<char>> &board, const std::string &word, size_t index, int row, int column)
    {
        if (index == word.size()) return true;
        if (row < 0 || row >= static_cast<int>(board.size()) || column < 0
            || column >= static_cast<int>(board[0].size()) || board[row][column] != word[index]) return false;
        const char value = board[row][column];
        board[row][column] = '\0';
        const bool found = search(board, word, index + 1, row + 1, column)
            || search(board, word, index + 1, row - 1, column)
            || search(board, word, index + 1, row, column + 1)
            || search(board, word, index + 1, row, column - 1);
        board[row][column] = value;
        return found;
    }

public:
    bool exist(std::vector<std::vector<char>> &board, const std::string &word)
    {
        for (int row = 0; row < static_cast<int>(board.size()); ++row)
            for (int column = 0; column < static_cast<int>(board[row].size()); ++column)
                if (search(board, word, 0, row, column)) return true;
        return false;
    }
};
