# 141. Linked List Cycle

class ListNode:
    def __init__(self, x: int, next_node: "ListNode | None" = None):
        self.val = x
        self.next = next_node


class Solution:
    def hasCycle(self, head: ListNode | None) -> bool:
        slow = fast = head
        while fast is not None and fast.next is not None:
            slow = slow.next
            fast = fast.next.next
            if slow is fast:
                return True
        return False
