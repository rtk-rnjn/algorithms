#include <cassert>
#include <cctype>
#include <string>

class Solution
{
public:
    bool isNumber(const std::string &value)
    {
        size_t index = 0;
        while (index < value.size() && std::isspace(static_cast<unsigned char>(value[index]))) ++index;
        if (index < value.size() && (value[index] == '+' || value[index] == '-')) ++index;
        bool digits = false;
        while (index < value.size() && std::isdigit(static_cast<unsigned char>(value[index])))
        {
            digits = true;
            ++index;
        }
        if (index < value.size() && value[index] == '.')
        {
            ++index;
            while (index < value.size() && std::isdigit(static_cast<unsigned char>(value[index])))
        {
            digits = true;
            ++index;
        }
        }
        if (!digits) return false;
        if (index < value.size() && (value[index] == 'e' || value[index] == 'E'))
        {
            ++index;
            if (index < value.size() && (value[index] == '+' || value[index] == '-')) ++index;
            const size_t exponentStart = index;
            while (index < value.size() && std::isdigit(static_cast<unsigned char>(value[index]))) ++index;
            if (index == exponentStart) return false;
        }
        while (index < value.size() && std::isspace(static_cast<unsigned char>(value[index]))) ++index;
        return index == value.size();
    }
};

int main()
{
    Solution solution;
    assert(solution.isNumber("0"));
    assert(solution.isNumber("  -90.5e+2 "));
    assert(solution.isNumber(".8"));
    assert(!solution.isNumber("e3"));
    assert(!solution.isNumber("1e"));
    assert(!solution.isNumber("."));
    return 0;
}
