#include <iostream>
#include <sstream>
#include <stack>
#include <string>
#include <unordered_map>
#include <vector>

std::string infix_to_postfix(const std::string &expression)
{
    const std::unordered_map<std::string, int> precedence = {{"+", 1}, {"-", 1}, {"*", 2}, {"/", 2}};
    std::stack<std::string> operators;
    std::vector<std::string> output;
    std::istringstream input(expression);
    std::string token;
    while (input >> token)
    {
        if (precedence.find(token) == precedence.end() && token != "(" && token != ")")
            output.push_back(token);
        else if (token == "(") operators.push(token);
        else if (token == ")")
        {
            while (!operators.empty() && operators.top() != "(")
            {
                output.push_back(operators.top());
                operators.pop();
            }
            if (operators.empty()) throw std::invalid_argument("unmatched closing parenthesis");
            operators.pop();
        }
        else
        {
            while (!operators.empty() && operators.top() != "("
                   && precedence.at(operators.top()) >= precedence.at(token))
            {
                output.push_back(operators.top());
                operators.pop();
            }
            operators.push(token);
        }
    }
    while (!operators.empty())
    {
        if (operators.top() == "(") throw std::invalid_argument("unmatched opening parenthesis");
        output.push_back(operators.top());
        operators.pop();
    }
    std::string result;
    for (const std::string &part : output) result += part + " ";
    if (!result.empty()) result.pop_back();
    return result;
}

int main()
{
    std::cout << infix_to_postfix("3 + 4 * 2") << std::endl;
}
