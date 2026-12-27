#include <iostream>

unsigned long long factorial_tail_recursive(unsigned int value, unsigned long long product = 1)
{
    if (value < 2) return product;
    return factorial_tail_recursive(value - 1, product * value);
}

int main()
{
    std::cout << factorial_tail_recursive(5) << std::endl;
}
