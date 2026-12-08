final class ReverseLinkedList {
    public static final class Node {
        public final int value;
        public Node next;

        public Node(final int nodeValue) {
            value = nodeValue;
        }
    }

    public static Node reverse(final Node head) {
        Node previous = null;
        Node current = head;
        while (current != null) {
            final Node following = current.next;
            current.next = previous;
            previous = current;
            current = following;
        }
        return previous;
    }

    public static void main(final String[] args) {
        final Node head = new Node(1);
        head.next = new Node(2);
        head.next.next = new Node(3);
        System.out.println(reverse(head).value);
    }
}
