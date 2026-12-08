#include <cassert>
#include <string>
#include <vector>

class Solution
{
public:
    bool isMatch(const std::string &text, const std::string &pattern)
    {
        std::vector<std::vector<bool>> match(text.size() + 1, std::vector<bool>(pattern.size() + 1));
        match[0][0] = true;
        for (size_t column = 2; column <= pattern.size(); column++)
        {
            if (pattern[column - 1] == '*') match[0][column] = match[0][column - 2];
        }
        for (size_t row = 1; row <= text.size(); row++)
        {
            for (size_t column = 1; column <= pattern.size(); column++)
            {
                if (pattern[column - 1] == '.' || pattern[column - 1] == text[row - 1])
                    match[row][column] = match[row - 1][column - 1];
                else if (pattern[column - 1] == '*' && column >= 2)
                {
                    match[row][column] = match[row][column - 2];
                    if (pattern[column - 2] == '.' || pattern[column - 2] == text[row - 1])
                        match[row][column] = match[row][column] || match[row - 1][column];
                }
            }
        }
        return match.back().back();
    }
};

int main()
{
    Solution solution;
    assert(!solution.isMatch("aa", "a"));
    assert(solution.isMatch("aa", "a*"));
    assert(solution.isMatch("aab", "c*a*b"));
    assert(!solution.isMatch("mississippi", "mis*is*p*."));
    return 0;
}
