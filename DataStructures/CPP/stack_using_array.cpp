#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

class StackUsingArray
{
    std::vector<int> items;
    std::size_t capacity;

public:
    explicit StackUsingArray(std::size_t limit) : capacity(limit)
    {
        if (limit == 0) throw std::invalid_argument("capacity must be positive");
        items.reserve(limit);
    }
    void push(int value)
    {
        if (items.size() == capacity) throw std::overflow_error("stack is full");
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
    StackUsingArray stack(3);
    stack.push(9);
    std::cout << stack.pop() << std::endl;
}
