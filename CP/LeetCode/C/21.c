#include <assert.h>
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

int main(void)
{
    struct ListNode first3 = {4, NULL};
    struct ListNode first2 = {2, &first3};
    struct ListNode first1 = {1, &first2};
    struct ListNode second3 = {4, NULL};
    struct ListNode second2 = {3, &second3};
    struct ListNode second1 = {1, &second2};
    struct ListNode *merged = mergeTwoLists(&first1, &second1);
    const int expected[] = {1, 1, 2, 3, 4, 4};
    for (size_t i = 0; i < sizeof(expected) / sizeof(expected[0]); i++)
    {
        assert(merged != NULL && merged->val == expected[i]);
        merged = merged->next;
    }
    assert(merged == NULL);
    return 0;
}
