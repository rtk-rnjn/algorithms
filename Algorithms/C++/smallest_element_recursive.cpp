#include <iostream>
#include <stdexcept>
#include <vector>

int find_smallest(const std::vector<int> &values, size_t index, int smallest)
{
    if (index == values.size()) return smallest;
    return find_smallest(values, index + 1, std::min(smallest, values[index]));
}

int smallest_element_recursive(const std::vector<int> &values)
{
    if (values.empty()) throw std::invalid_argument("values must not be empty");
    return find_smallest(values, 1, values[0]);
}

int main()
{
    std::cout << smallest_element_recursive({5, 2, 8, 1, 4}) << std::endl;
}
