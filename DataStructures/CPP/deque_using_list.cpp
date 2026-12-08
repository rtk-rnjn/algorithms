#include <iostream>
#include <list>
#include <stdexcept>

class DequeUsingList
{
    std::list<int> items;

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
    DequeUsingList deque;
    deque.addFront(4);
    deque.addRear(5);
    std::cout << deque.removeRear() << std::endl;
}
