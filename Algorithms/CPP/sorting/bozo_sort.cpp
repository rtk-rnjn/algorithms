#include <algorithm>
#include <iostream>
#include <random>
#include <vector>

void bozo_sort(std::vector<int> &values)
{
    std::random_device seed;
    std::mt19937 generator(seed());
    while (!std::is_sorted(values.begin(), values.end()))
    {
        std::uniform_int_distribution<size_t> choose(0, values.size() - 1);
        std::swap(values[choose(generator)], values[choose(generator)]);
    }
}

int main()
{
    std::vector<int> values = {2, 1};
    bozo_sort(values);
    for (int value : values) std::cout << value << " ";
}
