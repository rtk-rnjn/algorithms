#include <iostream>
#include <vector>

void fill_fibonacci(std::vector<unsigned long long> &values, size_t count, size_t index,
                    unsigned long long first, unsigned long long second)
{
    if (index == count) return;
    values.push_back(first);
    fill_fibonacci(values, count, index + 1, second, first + second);
}

std::vector<unsigned long long> fibonacci_series_recursive(size_t count)
{
    std::vector<unsigned long long> values;
    fill_fibonacci(values, count, 0, 0, 1);
    return values;
}

int main()
{
    for (auto value : fibonacci_series_recursive(10)) std::cout << value << " ";
}
