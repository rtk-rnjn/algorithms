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
