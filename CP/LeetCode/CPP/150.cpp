#include <cassert>
#include <stack>
#include <string>
#include <vector>

class Solution
{
public:
    int evalRPN(const std::vector<std::string> &tokens)
    {
        std::stack<int> values;
        for (const std::string &token : tokens)
        {
            if (token.size() == 1 && std::string("+-*/").find(token[0]) != std::string::npos)
            {
                const int right = values.top(); values.pop();
                const int left = values.top(); values.pop();
                if (token == "+") values.push(left + right);
                else if (token == "-") values.push(left - right);
                else if (token == "*") values.push(left * right);
                else values.push(left / right);
            }
            else values.push(std::stoi(token));
        }
        return values.top();
    }
};

int main()
{
    Solution solution;
    assert(solution.evalRPN({"2", "1", "+", "3", "*"}) == 9);
    assert(solution.evalRPN({"4", "13", "5", "/", "+"}) == 6);
    return 0;
}
