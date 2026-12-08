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

    public ListNode mergeTwoLists(final ListNode first, final ListNode second) {
        ListNode left = first;
        ListNode right = second;
        final ListNode sentinel = new ListNode(0);
        ListNode tail = sentinel;
        while (left != null && right != null) {
            if (left.getVal() <= right.getVal()) {
                tail.setNext(left);
                left = left.getNext();
            } else {
                tail.setNext(right);
                right = right.getNext();
            }
            tail = tail.getNext();
        }
        tail.setNext(left == null ? right : left);
        return sentinel.getNext();
    }
}
