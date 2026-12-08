struct ListNode
{
    int val;
    ListNode *next;

    ListNode(int value = 0, ListNode *following = nullptr) : val(value), next(following)
    {
    }
};
class Solution
{
public:
    ListNode *rotateRight(ListNode *head, int amount)
    {
        if (head == nullptr || head->next == nullptr) return head;
        int length = 1;
        ListNode *tail = head;
        while (tail->next != nullptr)
        {
            tail = tail->next;
            ++length;
        }
        const int shift = amount % length;
        if (shift == 0) return head;
        tail->next = head;
        ListNode *newTail = head;
        for (int i = 0; i < length - shift - 1; ++i) newTail = newTail->next;
        ListNode *newHead = newTail->next;
        newTail->next = nullptr;
        return newHead;
    }
};
