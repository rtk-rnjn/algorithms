#include <iostream>
#include <vector>

std::vector<unsigned long long> fibonacci_series(size_t count)
{
    std::vector<unsigned long long> values;
    unsigned long long first = 0;
    unsigned long long second = 1;
    for (size_t i = 0; i < count; ++i)
    {
        values.push_back(first);
        const unsigned long long next = first + second;
        first = second;
        second = next;
    }
    return values;
}

int main()
{
    for (auto value : fibonacci_series(10)) std::cout << value << " ";
}
