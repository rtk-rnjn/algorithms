#include <iostream>
#include <stdexcept>
#include <vector>

int recursive_sum(const std::vector<int> &row, const std::vector<std::vector<int>> &right,
                  size_t column, size_t index)
{
    if (index == row.size()) return 0;
    return row[index] * right[index][column] + recursive_sum(row, right, column, index + 1);
}

std::vector<std::vector<int>> recursive_matrix_multiplication(
    const std::vector<std::vector<int>> &left, const std::vector<std::vector<int>> &right)
{
    if (left.empty() || right.empty() || left[0].size() != right.size())
        throw std::invalid_argument("incompatible matrix dimensions");
    std::vector<std::vector<int>> result(left.size(), std::vector<int>(right[0].size()));
    for (size_t row = 0; row < left.size(); ++row)
        for (size_t column = 0; column < right[0].size(); ++column)
            result[row][column] = recursive_sum(left[row], right, column, 0);
    return result;
}

int main()
{
    std::cout << recursive_matrix_multiplication({{1, 2}, {3, 4}}, {{5, 6}, {7, 8}})[0][0] << std::endl;
}
