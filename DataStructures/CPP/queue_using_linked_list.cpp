#include <iostream>
#include <stdexcept>

class QueueUsingLinkedList
{
    struct Node
    {
        int value;
        Node *next;
        explicit Node(int item) : value(item), next(nullptr)
        {
        }
    };

    Node *front = nullptr;
    Node *rear = nullptr;

public:
    ~QueueUsingLinkedList()
    {
        while (front != nullptr)
        {
            Node *next = front->next;
            delete front;
            front = next;
        }
    }
    void enqueue(int value)
    {
        Node *node = new Node(value);
        if (rear == nullptr) front = node;
        else rear->next = node;
        rear = node;
    }
    int dequeue()
    {
        if (front == nullptr) throw std::underflow_error("queue is empty");
        Node *node = front;
        int value = node->value;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        delete node;
        return value;
    }
};

int main()
{
    QueueUsingLinkedList queue;
    queue.enqueue(6);
    std::cout << queue.dequeue() << std::endl;
}
