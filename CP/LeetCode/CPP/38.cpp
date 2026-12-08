#include <cassert>
#include <string>

class Solution
{
public:
    std::string countAndSay(int count)
    {
        std::string value = "1";
        for (int iteration = 1; iteration < count; ++iteration)
        {
            std::string next;
            for (size_t index = 0; index < value.size();)
            {
                size_t end = index + 1;
                while (end < value.size() && value[end] == value[index]) ++end;
                next += std::to_string(end - index) + value[index];
                index = end;
            }
            value = next;
        }
        return value;
    }
};

int main()
{
    Solution solution;
    assert(solution.countAndSay(1) == "1");
    assert(solution.countAndSay(4) == "1211");
    assert(solution.countAndSay(5) == "111221");
    return 0;
}
