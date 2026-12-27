#include <iostream>

double celsius_to_fahrenheit(double value)
{
    return value * 9 / 5 + 32;
}

int main()
{
    std::cout << celsius_to_fahrenheit(25) << std::endl;
}
