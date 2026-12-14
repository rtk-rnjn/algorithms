// 19. Remove Nth Node From End of List

final class Solution {
    static class ListNode {
        private int val;
        private ListNode next;

        ListNode(final int nodeValue) {
            this.val = nodeValue;
        }
    }

    public ListNode removeNthFromEnd(final ListNode head, final int n) {
        final ListNode dummy = new ListNode(0);
        dummy.next = head;
        ListNode slow = dummy;
        ListNode fast = dummy;
        for (int i = 0; i < n; i++) {
            fast = fast.next;
        }
        while (fast.next != null) {
            slow = slow.next;
            fast = fast.next;
        }
        slow.next = slow.next.next;
        return dummy.next;
    }
}
