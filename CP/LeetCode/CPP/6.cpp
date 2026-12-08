#include <cassert>
#include <string>
#include <vector>

class Solution
{
public:
    std::string convert(std::string text, int rows)
    {
        if (rows <= 1 || rows >= static_cast<int>(text.size())) return text;
        std::vector<std::string> lines(rows);
        int row = 0;
        int direction = 1;
        for (char value : text)
        {
            lines[row] += value;
            if (row == 0) direction = 1;
            if (row == rows - 1) direction = -1;
            row += direction;
        }
        std::string result;
        for (const std::string &line : lines) result += line;
        return result;
    }
};

int main()
{
    Solution solution;
    assert(solution.convert("PAYPALISHIRING", 3) == "PAHNAPLSIIGYIR");
    assert(solution.convert("PAYPALISHIRING", 4) == "PINALSIGYAHRPI");
    assert(solution.convert("A", 1) == "A");
    return 0;
}
