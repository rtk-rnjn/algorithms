final class ReverseLinkedList {
    public static final class Node {
        private final int value;
        private Node next;

        Node(final int nodeValue) {
            value = nodeValue;
        }

        public int getValue() {
            return value;
        }

        public Node getNext() {
            return next;
        }

        public void setNext(final Node following) {
            next = following;
        }
    }

    public static Node reverse(final Node head) {
        Node previous = null;
        Node current = head;
        while (current != null) {
            final Node following = current.getNext();
            current.setNext(previous);
            previous = current;
            current = following;
        }
        return previous;
    }

    public static void main(final String[] args) {
        final Node head = new Node(1);
        head.setNext(new Node(2));
        head.getNext().setNext(new Node(3));
        System.out.println(reverse(head).getValue());
    }
}
