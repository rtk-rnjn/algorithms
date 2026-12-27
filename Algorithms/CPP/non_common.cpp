#include <algorithm>
#include <iostream>
#include <vector>

std::vector<int> non_common(std::vector<int> left, std::vector<int> right)
{
    std::sort(left.begin(), left.end());
    std::sort(right.begin(), right.end());
    std::vector<int> result;
    size_t i = 0;
    size_t j = 0;
    while (i < left.size() && j < right.size())
    {
        if (left[i] < right[j]) result.push_back(left[i++]);
        else if (left[i] > right[j]) result.push_back(right[j++]);
        else { ++i; ++j; }
    }
    result.insert(result.end(), left.begin() + static_cast<long>(i), left.end());
    result.insert(result.end(), right.begin() + static_cast<long>(j), right.end());
    return result;
}

int main()
{
    for (int value : non_common({1, 2, 3, 4}, {2, 4, 6})) std::cout << value << " ";
}
