#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

class QueueUsingList
{
    std::vector<int> items;
    std::size_t front = 0;

public:
    void enqueue(int value)
    {
        items.push_back(value);
    }
    int dequeue()
    {
        if (front == items.size()) throw std::underflow_error("queue is empty");
        int value = items[front++];
        if (front > 32 && front * 2 >= items.size())
        {
            items.erase(items.begin(), items.begin() + static_cast<std::ptrdiff_t>(front));
            front = 0;
        }
        return value;
    }
};

int main()
{
    QueueUsingList queue;
    queue.enqueue(1);
    std::cout << queue.dequeue() << std::endl;
}
