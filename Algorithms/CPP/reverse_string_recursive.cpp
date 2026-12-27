#include <iostream>
#include <string>

std::string reverse_string_recursive(const std::string &value)
{
    if (value.size() < 2) return value;
    return value.back() + reverse_string_recursive(value.substr(0, value.size() - 1));
}

int main()
{
    std::cout << reverse_string_recursive("algorithm") << std::endl;
}
