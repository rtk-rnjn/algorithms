#include <iostream>
#include <numeric>

long long lcm(int left, int right)
{
    return std::lcm(static_cast<long long>(left), static_cast<long long>(right));
}

int main()
{
    std::cout << lcm(12, 18) << std::endl;
}
