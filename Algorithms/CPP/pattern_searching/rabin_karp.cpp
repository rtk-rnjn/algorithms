#include <iostream>
#include <string>

using namespace std;

int rabin_karp(const string &text, const string &pattern)
{
    const int base = 256;
    const int modulus = 101;
    const size_t length = pattern.size();
    if (length == 0)
    {
        return 0;
    }
    if (length > text.size())
    {
        return -1;
    }
    int power = 1;
    int pattern_hash = 0;
    int window_hash = 0;
    for (size_t i = 0; i < length - 1; i++)
    {
        power = power * base % modulus;
    }
    for (size_t i = 0; i < length; i++)
    {
        pattern_hash = (base * pattern_hash + static_cast<unsigned char>(pattern[i])) % modulus;
        window_hash = (base * window_hash + static_cast<unsigned char>(text[i])) % modulus;
    }
    for (size_t start = 0; start + length <= text.size(); start++)
    {
        if (pattern_hash == window_hash && text.compare(start, length, pattern) == 0)
        {
            return static_cast<int>(start);
        }
        if (start + length < text.size())
        {
            window_hash = (base * (window_hash - static_cast<unsigned char>(text[start]) * power)
                           + static_cast<unsigned char>(text[start + length])) % modulus;
            if (window_hash < 0)
            {
                window_hash += modulus;
            }
        }
    }
    return -1;
}

int main()
{
    cout << rabin_karp("GEEKS FOR GEEKS", "FOR") << endl;
}
