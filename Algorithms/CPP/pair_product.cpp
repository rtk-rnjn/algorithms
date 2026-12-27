#include <iostream>
#include <utility>
#include <vector>

std::vector<std::pair<int, int>> pair_product(const std::vector<int> &values, int target)
{
    std::vector<std::pair<int, int>> pairs;
    for (size_t left = 0; left < values.size(); ++left)
        for (size_t right = left + 1; right < values.size(); ++right)
            if (values[left] * values[right] == target) pairs.emplace_back(values[left], values[right]);
    return pairs;
}

int main()
{
    std::cout << pair_product({1, 2, 3, 4, 5, 6}, 6).size() << std::endl;
}
