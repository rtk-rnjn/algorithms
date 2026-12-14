// 83. Remove Duplicates from Sorted List
struct ListNode {int val;ListNode*next;ListNode(int x=0):val(x),next(nullptr){}};
class Solution {
public:
    ListNode* deleteDuplicates(ListNode*head){ListNode*current=head;while(current&&current->next){if(current->val==current->next->val)current->next=current->next->next;else current=current->next;}return head;}
};
