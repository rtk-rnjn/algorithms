# 21. Merge Two Sorted Lists

from __future__ import annotations


class ListNode:
    def __init__(self, val: int = 0, next_node: ListNode | None = None) -> None:
        self.val = val
        self.next = next_node


class Solution:
    def mergeTwoLists(
        self,
        list1: ListNode | None,
        list2: ListNode | None,
    ) -> ListNode | None:
        sentinel = ListNode()
        tail = sentinel
        while list1 is not None and list2 is not None:
            if list1.val <= list2.val:
                tail.next = list1
                list1 = list1.next
            else:
                tail.next = list2
                list2 = list2.next
            tail = tail.next
        tail.next = list1 if list1 is not None else list2
        return sentinel.next


if __name__ == "__main__":
    left = ListNode(1, ListNode(2, ListNode(4)))
    right = ListNode(1, ListNode(3, ListNode(4)))
    node = Solution().mergeTwoLists(left, right)
    result = []
    while node is not None:
        result.append(node.val)
        node = node.next
    print(result)
