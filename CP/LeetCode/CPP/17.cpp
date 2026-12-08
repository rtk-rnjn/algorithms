#include <cassert>
#include <string>
#include <vector>

class Solution
{
    const std::vector<std::string> letters = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

    void build(const std::string &digits, size_t index, std::string &current, std::vector<std::string> &result)
    {
        if (index == digits.size())
        {
            result.push_back(current);
            return;
        }
        for (char letter : letters[digits[index] - '0'])
        {
            current.push_back(letter);
            build(digits, index + 1, current, result);
            current.pop_back();
        }
    }

public:
    std::vector<std::string> letterCombinations(const std::string &digits)
    {
        std::vector<std::string> result;
        if (!digits.empty())
        {
            std::string current;
            build(digits, 0, current, result);
        }
        return result;
    }
};

int main()
{
    const std::vector<std::string> expected = {"ad", "ae", "af", "bd", "be", "bf", "cd", "ce", "cf"};
    Solution solution;
    assert(solution.letterCombinations("23") == expected);
    assert(solution.letterCombinations("").empty());
    return 0;
}
