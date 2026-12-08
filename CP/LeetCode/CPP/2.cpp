#include <vector>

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
    ListNode *addTwoNumbers(ListNode *left, ListNode *right)
    {
        ListNode sentinel;
        ListNode *tail = &sentinel;
        int carry = 0;
        while (left != nullptr || right != nullptr || carry != 0)
        {
            int sum = carry;
            if (left != nullptr)
            {
                sum += left->val;
                left = left->next;
            }
            if (right != nullptr)
            {
                sum += right->val;
                right = right->next;
            }
            tail->next = new ListNode(sum % 10);
            tail = tail->next;
            carry = sum / 10;
        }
        return sentinel.next;
    }
};
