final class Solution {
    public static final class ListNode {
        public int val;
        public ListNode next;

        public ListNode(final int value) {
            val = value;
        }
    }

    public ListNode mergeTwoLists(final ListNode first, final ListNode second) {
        ListNode left = first;
        ListNode right = second;
        final ListNode sentinel = new ListNode(0);
        ListNode tail = sentinel;
        while (left != null && right != null) {
            if (left.val <= right.val) {
                tail.next = left;
                left = left.next;
            } else {
                tail.next = right;
                right = right.next;
            }
            tail = tail.next;
        }
        tail.next = left == null ? right : left;
        return sentinel.next;
    }
}
