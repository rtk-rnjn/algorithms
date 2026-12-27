#include <iostream>
#include <string>

int string_to_int(const std::string &value)
{
    size_t consumed = 0;
    int result = std::stoi(value, &consumed);
    if (consumed != value.size()) throw std::invalid_argument("value must be an integer string");
    return result;
}

int main()
{
    std::cout << string_to_int("2026") << std::endl;
}
