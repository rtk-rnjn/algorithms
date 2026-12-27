#include <iostream>
#include <string>

std::string int_to_string(int value)
{
    return std::to_string(value);
}

int main()
{
    std::cout << int_to_string(2026) << std::endl;
}
