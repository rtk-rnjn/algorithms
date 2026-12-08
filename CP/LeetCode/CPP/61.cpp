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

int main()
{
    ListNode first(1);
    ListNode second(2);
    ListNode third(3);
    ListNode fourth(4);
    ListNode fifth(5);
    first.next = &second;
    second.next = &third;
    third.next = &fourth;
    fourth.next = &fifth;

    ListNode *result = Solution().rotateRight(&first, 7);
    const std::vector<int> expected = {4, 5, 1, 2, 3};
    for (int value : expected)
    {
        assert(result != nullptr && result->val == value);
        result = result->next;
    }
    assert(result == nullptr);
    return 0;
}
