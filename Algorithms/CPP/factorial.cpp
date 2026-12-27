#include <iostream>
#include <stdexcept>

unsigned long long factorial(unsigned int value)
{
    unsigned long long result = 1;
    for (unsigned int factor = 2; factor <= value; ++factor) result *= factor;
    return result;
}

int main()
{
    std::cout << factorial(5) << std::endl;
}
