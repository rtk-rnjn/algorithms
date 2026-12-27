#include <iostream>

bool is_prime(int value)
{
    if (value < 2) return false;
    for (int divisor = 2; divisor <= value / divisor; ++divisor)
        if (value % divisor == 0) return false;
    return true;
}

int main()
{
    std::cout << is_prime(29) << std::endl;
}
