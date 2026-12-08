#include <iostream>
#include <vector>

int single_occurrence(const std::vector<int> &values)
{
    int result = 0;
    for (int value : values) result ^= value;
    return result;
}

int main()
{
    std::cout << single_occurrence({1, 2, 3, 2, 1}) << std::endl;
}
