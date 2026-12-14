// 83. Remove Duplicates from Sorted List

final class Solution {
    static class ListNode {
        private int val;
        private ListNode next;

        ListNode(final int nodeValue) {
            this.val = nodeValue;
        }
    }

    public ListNode deleteDuplicates(final ListNode head) {
        ListNode current = head;
        while (current != null && current.next != null) {
            if (current.val == current.next.val) {
                current.next = current.next.next;
            } else {
                current = current.next;
            }
        }
        return head;
    }
}
