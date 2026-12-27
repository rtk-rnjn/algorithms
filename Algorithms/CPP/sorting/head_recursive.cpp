#include <iostream>
#include <vector>

void print_head_recursive(const std::vector<int> &values, size_t index)
{
    if (index == values.size()) return;
    std::cout << values[index] << std::endl;
    print_head_recursive(values, index + 1);
}

int main()
{
    print_head_recursive({4, 5, 6, 7, 8, 9}, 0);
}
