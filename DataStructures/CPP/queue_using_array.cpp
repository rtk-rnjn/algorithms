#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

class QueueUsingArray
{
    std::vector<int> items;
    std::size_t front = 0;
    std::size_t count = 0;

public:
    explicit QueueUsingArray(std::size_t capacity) : items(capacity)
    {
        if (capacity == 0) throw std::invalid_argument("capacity must be positive");
    }
    void enqueue(int value)
    {
        if (count == items.size()) throw std::overflow_error("queue is full");
        items[(front + count) % items.size()] = value;
        ++count;
    }
    int dequeue()
    {
        if (count == 0) throw std::underflow_error("queue is empty");
        int value = items[front];
        front = (front + 1) % items.size();
        --count;
        return value;
    }
};

int main()
{
    QueueUsingArray queue(3);
    queue.enqueue(5);
    std::cout << queue.dequeue() << std::endl;
}
