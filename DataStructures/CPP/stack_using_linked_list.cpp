#include <iostream>
#include <stdexcept>

class StackUsingLinkedList
{
    struct Node
    {
        int value;
        Node *next;
        explicit Node(int item, Node *following) : value(item), next(following)
        {
        }
    };

    Node *top = nullptr;

public:
    ~StackUsingLinkedList()
    {
        while (top != nullptr)
        {
            Node *next = top->next;
            delete top;
            top = next;
        }
    }
    void push(int value)
    {
        top = new Node(value, top);
    }
    int pop()
    {
        if (top == nullptr) throw std::underflow_error("stack is empty");
        Node *node = top;
        int value = node->value;
        top = top->next;
        delete node;
        return value;
    }
};

int main()
{
    StackUsingLinkedList stack;
    stack.push(4);
    std::cout << stack.pop() << std::endl;
}
