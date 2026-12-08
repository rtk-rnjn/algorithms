#include <stdlib.h>

struct ListNode
{
    int val;
    struct ListNode *next;
};

struct ListNode *mergeTwoLists(struct ListNode *first, struct ListNode *second)
{
    struct ListNode sentinel = {0, NULL};
    struct ListNode *tail = &sentinel;
    while (first != NULL && second != NULL)
    {
        if (first->val <= second->val)
        {
            tail->next = first;
            first = first->next;
        }
        else
        {
            tail->next = second;
            second = second->next;
        }
        tail = tail->next;
    }
    tail->next = first == NULL ? second : first;
    return sentinel.next;
}
