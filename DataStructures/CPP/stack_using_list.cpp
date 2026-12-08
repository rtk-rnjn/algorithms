#include <iostream>
#include <stdexcept>
#include <vector>

class StackUsingList
{
    std::vector<int> items;

public:
    void push(int value)
    {
        items.push_back(value);
    }
    int pop()
    {
        if (items.empty()) throw std::underflow_error("stack is empty");
        int value = items.back();
        items.pop_back();
        return value;
    }
};

int main()
{
    StackUsingList stack;
    stack.push(2);
    stack.push(4);
    std::cout << stack.pop() << std::endl;
}
