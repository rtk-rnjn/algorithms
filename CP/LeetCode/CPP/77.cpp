#include <cassert>
#include <vector>

class Solution
{
    void build(int next, int limit, int remaining, std::vector<int> &current, std::vector<std::vector<int>> &result)
    {
        if (remaining == 0)
        {
            result.push_back(current);
            return;
        }
        for (int value = next; value <= limit - remaining + 1; ++value)
        {
            current.push_back(value);
            build(value + 1, limit, remaining - 1, current, result);
            current.pop_back();
        }
    }

public:
    std::vector<std::vector<int>> combine(int n, int k)
    {
        std::vector<std::vector<int>> result;
        std::vector<int> current;
        build(1, n, k, current, result);
        return result;
    }
};

int main()
{
    const auto combinations = Solution().combine(4, 2);
    assert(combinations.size() == 6);
    assert(combinations.front() == std::vector<int>({1, 2}));
    assert(combinations.back() == std::vector<int>({3, 4}));
    return 0;
}
