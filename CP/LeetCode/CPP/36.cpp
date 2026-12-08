#include <cassert>
#include <string>
#include <unordered_set>
#include <vector>

class Solution
{
public:
    bool isValidSudoku(const std::vector<std::vector<char>> &board)
    {
        std::unordered_set<std::string> seen;
        for (int row = 0; row < 9; ++row)
        {
            for (int column = 0; column < 9; ++column)
            {
                const char value = board[row][column];
                if (value == '.') continue;
                const int box = row / 3 * 3 + column / 3;
                if (!seen.insert(std::string(1, value) + " row " + std::to_string(row)).second
                    || !seen.insert(std::string(1, value) + " col " + std::to_string(column)).second
                    || !seen.insert(std::string(1, value) + " box " + std::to_string(box)).second) return false;
            }
        }
        return true;
    }
};

int main()
{
    std::vector<std::vector<char>> board = {
        {'5', '3', '.', '.', '7', '.', '.', '.', '.'},
        {'6', '.', '.', '1', '9', '5', '.', '.', '.'},
        {'.', '9', '8', '.', '.', '.', '.', '6', '.'},
        {'8', '.', '.', '.', '6', '.', '.', '.', '3'},
        {'4', '.', '.', '8', '.', '3', '.', '.', '1'},
        {'7', '.', '.', '.', '2', '.', '.', '.', '6'},
        {'.', '6', '.', '.', '.', '.', '2', '8', '.'},
        {'.', '.', '.', '4', '1', '9', '.', '.', '5'},
        {'.', '.', '.', '.', '8', '.', '.', '7', '9'},
    };
    Solution solution;
    assert(solution.isValidSudoku(board));
    board[0][1] = '5';
    assert(!solution.isValidSudoku(board));
    return 0;
}
