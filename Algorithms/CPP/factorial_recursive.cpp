#include <iostream>

unsigned long long factorial_recursive(unsigned int value)
{
    if (value < 2) return 1;
    return value * factorial_recursive(value - 1);
}

int main()
{
    std::cout << factorial_recursive(5) << std::endl;
}
