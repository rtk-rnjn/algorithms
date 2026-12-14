// 160. Intersection of Two Linked Lists
#include <stddef.h>
struct ListNode{int val;struct ListNode*next;};
struct ListNode* getIntersectionNode(struct ListNode*headA,struct ListNode*headB){
    struct ListNode*left=headA,*right=headB;while(left!=right){left=left?left->next:headB;right=right?right->next:headA;}return left;
}
