#include <iostream>

struct Node
{
    int value;
    Node *next;
};

Node *reverse_linked_list(Node *head)
{
    Node *previous = nullptr;
    Node *current = head;
    while (current != nullptr)
    {
        Node *following = current->next;
        current->next = previous;
        previous = current;
        current = following;
    }
    return previous;
}

int main()
{
    Node third = {3, nullptr};
    Node second = {2, &third};
    Node first = {1, &second};
    Node *head = reverse_linked_list(&first);
    std::cout << head->value << std::endl;
}
