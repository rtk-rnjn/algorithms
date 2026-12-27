#include <iostream>
#include <stdexcept>
#include <vector>

std::vector<std::vector<int>> matrix_multiplication(const std::vector<std::vector<int>> &left,
                                                     const std::vector<std::vector<int>> &right)
{
    if (left.empty() || right.empty() || left[0].size() != right.size())
        throw std::invalid_argument("incompatible matrix dimensions");
    std::vector<std::vector<int>> result(left.size(), std::vector<int>(right[0].size()));
    for (size_t row = 0; row < left.size(); ++row)
        for (size_t column = 0; column < right[0].size(); ++column)
            for (size_t index = 0; index < right.size(); ++index)
                result[row][column] += left[row][index] * right[index][column];
    return result;
}

int main()
{
    const auto result = matrix_multiplication({{1, 2}, {3, 4}}, {{5, 6}, {7, 8}});
    std::cout << result[0][0] << std::endl;
}
