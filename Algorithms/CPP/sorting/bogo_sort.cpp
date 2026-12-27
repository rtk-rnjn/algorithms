#include <algorithm>
#include <iostream>
#include <random>
#include <vector>

void bogo_sort(std::vector<int> &values)
{
    std::random_device seed;
    std::mt19937 generator(seed());
    while (!std::is_sorted(values.begin(), values.end())) std::shuffle(values.begin(), values.end(), generator);
}

int main()
{
    std::vector<int> values = {2, 1};
    bogo_sort(values);
    for (int value : values) std::cout << value << " ";
}
