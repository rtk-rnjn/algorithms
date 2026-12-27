#include <iostream>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <string>

int evaluate_postfix(const std::string &expression)
{
    std::istringstream input(expression);
    std::stack<int> values;
    std::string token;
    while (input >> token)
    {
        if (token.size() == 1 && std::string("+-*/").find(token[0]) != std::string::npos)
        {
            if (values.size() < 2) throw std::invalid_argument("not enough operands");
            const int right = values.top(); values.pop();
            const int left = values.top(); values.pop();
            if (token == "+") values.push(left + right);
            else if (token == "-") values.push(left - right);
            else if (token == "*") values.push(left * right);
            else values.push(left / right);
        }
        else values.push(std::stoi(token));
    }
    if (values.size() != 1) throw std::invalid_argument("invalid postfix expression");
    return values.top();
}

int main()
{
    std::cout << evaluate_postfix("12 3 4 * +") << std::endl;
}
