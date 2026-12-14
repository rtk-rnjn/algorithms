// 19. Remove Nth Node From End of List

final class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(final int val) { this.val = val; }
    }

    public ListNode removeNthFromEnd(ListNode head, final int n) {
        final ListNode dummy = new ListNode(0);
        dummy.next = head;
        ListNode slow = dummy;
        ListNode fast = dummy;
        for (int i = 0; i < n; i++) fast = fast.next;
        while (fast.next != null) {
            slow = slow.next;
            fast = fast.next;
        }
        slow.next = slow.next.next;
        return dummy.next;
    }
}
