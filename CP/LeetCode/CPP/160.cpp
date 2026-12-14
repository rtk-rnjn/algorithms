// 160. Intersection of Two Linked Lists
struct ListNode {int val;ListNode*next;ListNode(int x=0):val(x),next(nullptr){}};
class Solution {
public:
    ListNode* getIntersectionNode(ListNode*headA,ListNode*headB){
        ListNode*left=headA,*right=headB;
        while(left!=right){left=left?left->next:headB;right=right?right->next:headA;}
        return left;
    }
};
