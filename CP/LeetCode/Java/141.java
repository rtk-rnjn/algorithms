// 141. Linked List Cycle

final class Solution {
    static class ListNode {
        private int val;
        private ListNode next;

        ListNode(final int nodeValue) {
            this.val = nodeValue;
            next = null;
        }
    }

    public boolean hasCycle(final ListNode head) {
        ListNode slow = head;
        ListNode fast = head;
        while (fast != null && fast.next != null) {
            slow = slow.next;
            fast = fast.next.next;
            if (slow == fast) {
                return true;
            }
        }
        return false;
    }
}
