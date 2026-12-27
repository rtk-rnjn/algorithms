#include <iostream>
#include <string>

bool is_armstrong(int value)
{
    if (value < 0) return false;
    const std::string digits = std::to_string(value);
    int sum = 0;
    for (char digit : digits)
    {
        int power = 1;
        for (size_t i = 0; i < digits.size(); ++i) power *= digit - '0';
        sum += power;
    }
    return sum == value;
}

int main()
{
    std::cout << is_armstrong(153) << std::endl;
}
