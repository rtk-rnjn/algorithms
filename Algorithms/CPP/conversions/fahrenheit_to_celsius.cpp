#include <iostream>

double fahrenheit_to_celsius(double value)
{
    return (value - 32) * 5 / 9;
}

int main()
{
    std::cout << fahrenheit_to_celsius(77) << std::endl;
}
