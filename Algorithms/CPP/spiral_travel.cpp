#include <iostream>
#include <vector>

std::vector<int> spiral_travel(const std::vector<std::vector<int>> &matrix)
{
    if (matrix.empty() || matrix[0].empty()) return {};
    int top = 0;
    int bottom = static_cast<int>(matrix.size()) - 1;
    int left = 0;
    int right = static_cast<int>(matrix[0].size()) - 1;
    std::vector<int> values;
    while (top <= bottom && left <= right)
    {
        for (int column = left; column <= right; ++column) values.push_back(matrix[top][column]);
        ++top;
        for (int row = top; row <= bottom; ++row) values.push_back(matrix[row][right]);
        --right;
        if (top <= bottom)
        {
            for (int column = right; column >= left; --column) values.push_back(matrix[bottom][column]);
            --bottom;
        }
        if (left <= right)
        {
            for (int row = bottom; row >= top; --row) values.push_back(matrix[row][left]);
            ++left;
        }
    }
    return values;
}

int main()
{
    for (int value : spiral_travel({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}})) std::cout << value << " ";
}
