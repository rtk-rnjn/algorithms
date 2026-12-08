#include <cstddef>
#include <iostream>

class DoublyCircularLinkedList
{
    struct Node
    {
        int value;
        Node *next;
        Node *previous;
        explicit Node(int item) : value(item), next(this), previous(this)
        {
        }
    };

    Node *head = nullptr;
    std::size_t count = 0;

public:
    ~DoublyCircularLinkedList()
    {
        while (head != nullptr) remove(head->value);
    }

    void append(int value)
    {
        Node *node = new Node(value);
        if (head == nullptr) head = node;
        else
        {
            Node *tail = head->previous;
            node->next = head;
            node->previous = tail;
            tail->next = node;
            head->previous = node;
        }
        ++count;
    }

    bool remove(int value)
    {
        Node *current = head;
        for (std::size_t i = 0; i < count; ++i)
        {
            if (current->value == value)
            {
                if (count == 1) head = nullptr;
                else
                {
                    current->previous->next = current->next;
                    current->next->previous = current->previous;
                    if (current == head) head = current->next;
                }
                delete current;
                --count;
                return true;
            }
            current = current->next;
        }
        return false;
    }
};

int main()
{
    DoublyCircularLinkedList values;
    values.append(2);
    values.append(4);
    values.remove(2);
}
