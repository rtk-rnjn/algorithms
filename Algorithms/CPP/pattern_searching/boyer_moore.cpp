#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

int boyer_moore(const string &text, const string &pattern)
{
    if (pattern.empty())
    {
        return 0;
    }
    unordered_map<char, int> last_occurrence;
    for (size_t i = 0; i < pattern.size(); i++)
    {
        last_occurrence[pattern[i]] = static_cast<int>(i);
    }
    size_t start = 0;
    while (start + pattern.size() <= text.size())
    {
        int index = static_cast<int>(pattern.size()) - 1;
        while (index >= 0 && pattern[index] == text[start + static_cast<size_t>(index)])
        {
            index--;
        }
        if (index < 0)
        {
            return static_cast<int>(start);
        }
        const auto found = last_occurrence.find(text[start + static_cast<size_t>(index)]);
        const int previous = found == last_occurrence.end() ? -1 : found->second;
        start += static_cast<size_t>(max(1, index - previous));
    }
    return -1;
}

int main()
{
    cout << boyer_moore("HERE IS A SIMPLE EXAMPLE", "EXAMPLE") << endl;
}
