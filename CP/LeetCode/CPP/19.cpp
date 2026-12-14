// 19. Remove Nth Node From End of List
struct ListNode { int val; ListNode* next; ListNode(int x=0):val(x),next(nullptr){} };
class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head,int n){
        ListNode dummy(0);dummy.next=head;
        ListNode* slow=&dummy;ListNode* fast=&dummy;
        for(int i=0;i<n;i++)fast=fast->next;
        while(fast->next){slow=slow->next;fast=fast->next;}
        slow->next=slow->next->next;
        return dummy.next;
    }
};
