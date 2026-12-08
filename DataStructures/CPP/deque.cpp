#include <deque>
#include <iostream>
#include <stdexcept>

class Deque
{
    std::deque<int> items;

public:
    void addFront(int value)
    {
        items.push_front(value);
    }
    void addRear(int value)
    {
        items.push_back(value);
    }
    int removeFront()
    {
        if (items.empty()) throw std::underflow_error("deque is empty");
        int value = items.front();
        items.pop_front();
        return value;
    }
    int removeRear()
    {
        if (items.empty()) throw std::underflow_error("deque is empty");
        int value = items.back();
        items.pop_back();
        return value;
    }
};

int main()
{
    Deque deque;
    deque.addFront(2);
    deque.addRear(3);
    std::cout << deque.removeFront() << std::endl;
}
