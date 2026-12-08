#include <cassert>
#include <unordered_map>
#include <vector>

class Solution
{
public:
    bool containsNearbyDuplicate(const std::vector<int> &values, int distance)
    {
        std::unordered_map<int, int> lastIndex;
        for (int index = 0; index < static_cast<int>(values.size()); ++index)
        {
            const auto found = lastIndex.find(values[index]);
            if (found != lastIndex.end() && index - found->second <= distance) return true;
            lastIndex[values[index]] = index;
        }
        return false;
    }
};

int main()
{
    Solution solution;
    assert(solution.containsNearbyDuplicate({1, 2, 3, 1}, 3));
    assert(solution.containsNearbyDuplicate({1, 0, 1, 1}, 1));
    assert(!solution.containsNearbyDuplicate({1, 2, 3, 1}, 2));
    return 0;
}
