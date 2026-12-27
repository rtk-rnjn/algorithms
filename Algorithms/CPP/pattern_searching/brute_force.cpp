#include <iostream>
#include <string>

using namespace std;

int brute_force(const string &text, const string &pattern)
{
    if (pattern.empty())
    {
        return 0;
    }
    for (size_t start = 0; start + pattern.size() <= text.size(); start++)
    {
        if (text.compare(start, pattern.size(), pattern) == 0)
        {
            return static_cast<int>(start);
        }
    }
    return -1;
}

int main()
{
    cout << brute_force("ABABDABACDABABCABAB", "ABABCABAB") << endl;
}
