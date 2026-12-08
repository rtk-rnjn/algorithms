#include <cassert>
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

int main()
{
    ListNode left_2(2);
    ListNode left_4(4);
    ListNode left_3(3);
    left_2.next = &left_4;
    left_4.next = &left_3;
    ListNode right_5(5);
    ListNode right_6(6);
    ListNode right_4(4);
    right_5.next = &right_6;
    right_6.next = &right_4;

    ListNode *result = Solution().addTwoNumbers(&left_2, &right_5);
    assert(result != nullptr && result->val == 7);
    assert(result->next != nullptr && result->next->val == 0);
    assert(result->next->next != nullptr && result->next->next->val == 8);
    assert(result->next->next->next == nullptr);
    while (result != nullptr)
    {
        ListNode *next = result->next;
        delete result;
        result = next;
    }
    return 0;
}
