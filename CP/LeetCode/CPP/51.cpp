#include <cassert>
#include <string>
#include <vector>

class Solution
{
    void place(int row, std::vector<std::string> &board, std::vector<std::vector<std::string>> &result)
    {
        const int size = static_cast<int>(board.size());
        if (row == size)
        {
            result.push_back(board);
            return;
        }
        for (int column = 0; column < size; ++column)
        {
            bool safe = true;
            for (int previous = 0; previous < row; ++previous)
                if (board[previous][column] == 'Q'
                    || (column - row + previous >= 0 && column - row + previous < size
                        && board[previous][column - row + previous] == 'Q')
                    || (column + row - previous < size
                        && board[previous][column + row - previous] == 'Q'))
                {
                    safe = false;
                }
            if (safe)
            {
                board[row][column] = 'Q';
                place(row + 1, board, result);
                board[row][column] = '.';
            }
        }
    }

public:
    std::vector<std::vector<std::string>> solveNQueens(int size)
    {
        std::vector<std::vector<std::string>> result;
        std::vector<std::string> board(size, std::string(size, '.'));
        place(0, board, result);
        return result;
    }
};

int main()
{
    const auto boards = Solution().solveNQueens(4);
    assert(boards.size() == 2);
    assert(Solution().solveNQueens(1) == std::vector<std::vector<std::string>>({{"Q"}}));
    return 0;
}
