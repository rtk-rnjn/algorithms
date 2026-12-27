#include <iostream>
#include <numeric>

int gcd(int left, int right)
{
    return std::gcd(left, right);
}

int main()
{
    std::cout << gcd(10, 15) << std::endl;
}
