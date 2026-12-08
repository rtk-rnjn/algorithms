#include <algorithm>
#include <string>

class Solution
{
public:
    int maxDepth(const std::string &value)
    {
        int depth = 0;
        int maximum = 0;
        for (char character : value)
        {
            if (character == '(') maximum = std::max(maximum, ++depth);
            else if (character == ')') --depth;
        }
        return maximum;
    }
};
