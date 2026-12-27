#include <iostream>
#include <string>
#include <vector>

std::vector<std::string> lyndonFactorization(const std::string &text)
{
    std::vector<std::string> factors;
    std::size_t start = 0;
    while (start < text.size())
    {
        std::size_t scan = start + 1, candidate = start;
        while (scan < text.size() && text[candidate] <= text[scan])
        {
            if (text[candidate] < text[scan]) candidate = start;
            else ++candidate;
            ++scan;
        }
        std::size_t factorLength = scan - candidate;
        while (start <= candidate)
        {
            factors.push_back(text.substr(start, factorLength));
            start += factorLength;
        }
    }
    return factors;
}

int main()
{
    for (const auto &factor : lyndonFactorization("banana")) std::cout << factor << " ";
    std::cout << '\n';
}
