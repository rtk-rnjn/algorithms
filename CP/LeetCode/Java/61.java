final class Solution {
    public static final class ListNode {
        public int val;
        public ListNode next;

        public ListNode(final int value) {
            val = value;
        }
    }

    public ListNode rotateRight(final ListNode head, final int amount) {
        if (head == null || head.next == null || amount == 0) {
            return head;
        }
        int length = 1;
        ListNode tail = head;
        while (tail.next != null) {
            tail = tail.next;
            length++;
        }
        final int shift = amount % length;
        if (shift == 0) {
            return head;
        }
        tail.next = head;
        ListNode newTail = head;
        for (int i = 0; i < length - shift - 1; i++) {
            newTail = newTail.next;
        }
        final ListNode newHead = newTail.next;
        newTail.next = null;
        return newHead;
    }
}
