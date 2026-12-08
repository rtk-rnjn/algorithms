#include <iostream>
#include <string>
#include <vector>

using namespace std;

int kmp(const string &text, const string &pattern)
{
    if (pattern.empty())
    {
        return 0;
    }
    vector<size_t> prefix(pattern.size(), 0);
    for (size_t i = 1, matched = 0; i < pattern.size();)
    {
        if (pattern[i] == pattern[matched])
        {
            prefix[i++] = ++matched;
        }
        else if (matched > 0)
        {
            matched = prefix[matched - 1];
        }
        else
        {
            i++;
        }
    }
    for (size_t i = 0, matched = 0; i < text.size();)
    {
        if (text[i] == pattern[matched])
        {
            i++;
            if (++matched == pattern.size())
            {
                return static_cast<int>(i - matched);
            }
        }
        else if (matched > 0)
        {
            matched = prefix[matched - 1];
        }
        else
        {
            i++;
        }
    }
    return -1;
}

int main()
{
    cout << kmp("ABABDABACDABABCABAB", "ABABCABAB") << endl;
}
