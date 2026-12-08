#include <cassert>
#include <string>
#include <vector>

class Solution
{
public:
    bool isInterleave(const std::string &first, const std::string &second, const std::string &target)
    {
        if (first.size() + second.size() != target.size()) return false;
        std::vector<bool> possible(second.size() + 1);
        possible[0] = true;
        for (size_t j = 1; j <= second.size(); ++j) possible[j] = possible[j - 1] && second[j - 1] == target[j - 1];
        for (size_t i = 1; i <= first.size(); ++i)
        {
            possible[0] = possible[0] && first[i - 1] == target[i - 1];
            for (size_t j = 1; j <= second.size(); ++j)
                possible[j] = (possible[j] && first[i - 1] == target[i + j - 1])
                    || (possible[j - 1] && second[j - 1] == target[i + j - 1]);
        }
        return possible.back();
    }
};

int main()
{
    Solution solution;
    assert(solution.isInterleave("aabcc", "dbbca", "aadbbcbcac"));
    assert(!solution.isInterleave("aabcc", "dbbca", "aadbbbaccc"));
    assert(solution.isInterleave("", "", ""));
    return 0;
}
