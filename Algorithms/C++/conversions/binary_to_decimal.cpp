#include <iostream>
#include <stdexcept>
#include <string>

long long binary_to_decimal(const std::string &value)
{
    if (value.empty() || value.find_first_not_of("01") != std::string::npos)
        throw std::invalid_argument("value must contain binary digits");
    return std::stoll(value, nullptr, 2);
}

int main()
{
    std::cout << binary_to_decimal("10101") << std::endl;
}
