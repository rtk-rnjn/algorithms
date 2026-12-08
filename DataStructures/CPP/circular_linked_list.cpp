#include <cstddef>
#include <iostream>

class CircularLinkedList
{
    struct Node
    {
        int value;
        Node *next;
        explicit Node(int item) : value(item), next(nullptr)
        {
        }
    };

    Node *tail = nullptr;
    std::size_t count = 0;

public:
    ~CircularLinkedList()
    {
        while (count > 0) removeFront();
    }

    void append(int value)
    {
        Node *node = new Node(value);
        if (tail == nullptr) node->next = node;
        else
        {
            node->next = tail->next;
            tail->next = node;
        }
        tail = node;
        ++count;
    }

    bool removeFront()
    {
        if (tail == nullptr) return false;
        Node *head = tail->next;
        if (head == tail) tail = nullptr;
        else tail->next = head->next;
        delete head;
        --count;
        return true;
    }

    void print() const
    {
        if (tail == nullptr) return;
        const Node *current = tail->next;
        do
        {
            std::cout << current->value << " ";
            current = current->next;
        } while (current != tail->next);
        std::cout << std::endl;
    }
};

int main()
{
    CircularLinkedList list;
    list.append(1);
    list.append(2);
    list.append(3);
    list.print();
}
