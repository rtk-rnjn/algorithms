#include <iostream>
#include <stdexcept>
#include <vector>

int smallest_element(const std::vector<int> &values)
{
    if (values.empty()) throw std::invalid_argument("values must not be empty");
    int smallest = values[0];
    for (int value : values) if (value < smallest) smallest = value;
    return smallest;
}

int main()
{
    std::cout << smallest_element({5, 2, 8, 1, 4}) << std::endl;
}
