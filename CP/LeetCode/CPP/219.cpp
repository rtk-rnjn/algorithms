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
