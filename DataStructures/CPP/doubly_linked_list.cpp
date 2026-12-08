#include <iostream>

class DoublyLinkedList
{
    struct Node
    {
        int value;
        Node *next;
        Node *previous;
        explicit Node(int item) : value(item), next(nullptr), previous(nullptr)
        {
        }
    };

    Node *head = nullptr;
    Node *tail = nullptr;

public:
    ~DoublyLinkedList()
    {
        while (head != nullptr)
        {
            Node *next = head->next;
            delete head;
            head = next;
        }
    }

    void append(int value)
    {
        Node *node = new Node(value);
        node->previous = tail;
        if (tail == nullptr) head = node;
        else tail->next = node;
        tail = node;
    }

    bool remove(int value)
    {
        Node *current = head;
        while (current != nullptr && current->value != value) current = current->next;
        if (current == nullptr) return false;
        if (current->previous == nullptr) head = current->next;
        else current->previous->next = current->next;
        if (current->next == nullptr) tail = current->previous;
        else current->next->previous = current->previous;
        delete current;
        return true;
    }
};

int main()
{
    DoublyLinkedList values;
    values.append(1);
    values.append(2);
    values.remove(1);
}
