#include <cassert>
#include <string>

class Solution
{
public:
    bool isSubsequence(const std::string &source, const std::string &target)
    {
        size_t index = 0;
        for (char value : target) if (index < source.size() && source[index] == value) ++index;
        return index == source.size();
    }
};

int main()
{
    Solution solution;
    assert(solution.isSubsequence("abc", "ahbgdc"));
    assert(!solution.isSubsequence("axc", "ahbgdc"));
    assert(solution.isSubsequence("", "anything"));
    return 0;
}
