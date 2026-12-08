#include <vector>

class Solution
{
public:
    void setZeroes(std::vector<std::vector<int>> &matrix)
    {
        const int rows = static_cast<int>(matrix.size());
        const int columns = static_cast<int>(matrix[0].size());
        bool firstColumn = false;
        for (int row = 0; row < rows; ++row)
        {
            if (matrix[row][0] == 0) firstColumn = true;
            for (int column = 1; column < columns; ++column)
                if (matrix[row][column] == 0)
                {
                    matrix[row][0] = 0;
                    matrix[0][column] = 0;
                }
        }
        for (int row = rows - 1; row >= 0; --row)
        {
            for (int column = columns - 1; column > 0; --column)
                if (matrix[row][0] == 0 || matrix[0][column] == 0) matrix[row][column] = 0;
            if (firstColumn) matrix[row][0] = 0;
        }
    }
};
