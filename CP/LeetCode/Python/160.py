# 160. Intersection of Two Linked Lists

class ListNode:
    def __init__(self, val: int = 0, next: "ListNode | None" = None):
        self.val = val
        self.next = next


class Solution:
    def getIntersectionNode(self, headA: ListNode | None, headB: ListNode | None) -> ListNode | None:
        left, right = headA, headB
        while left is not right:
            left = left.next if left else headB
            right = right.next if right else headA
        return left
