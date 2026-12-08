final class Solution {
    public static final class ListNode {
        private final int val;
        private ListNode next;

        ListNode(final int value) {
            val = value;
        }

        public int getVal() {
            return val;
        }

        public ListNode getNext() {
            return next;
        }

        public void setNext(final ListNode following) {
            next = following;
        }
    }

    public ListNode rotateRight(final ListNode head, final int amount) {
        if (head == null || head.getNext() == null || amount == 0) {
            return head;
        }
        int length = 1;
        ListNode tail = head;
        while (tail.getNext() != null) {
            tail = tail.getNext();
            length++;
        }
        final int shift = amount % length;
        if (shift == 0) {
            return head;
        }
        tail.setNext(head);
        ListNode newTail = head;
        for (int i = 0; i < length - shift - 1; i++) {
            newTail = newTail.getNext();
        }
        final ListNode newHead = newTail.getNext();
        newTail.setNext(null);
        return newHead;
    }
}
