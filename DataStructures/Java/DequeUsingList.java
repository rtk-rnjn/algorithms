import java.util.LinkedList;

final class DequeUsingList {
    private final LinkedList<Integer> items = new LinkedList<>();

    public void addFront(final int value) {
        items.addFirst(value);
    }

    public void addRear(final int value) {
        items.addLast(value);
    }

    public int removeFront() {
        if (items.isEmpty()) {
            throw new IllegalStateException("deque is empty");
        }
        return items.removeFirst();
    }

    public int removeRear() {
        if (items.isEmpty()) {
            throw new IllegalStateException("deque is empty");
        }
        return items.removeLast();
    }

    public static void main(final String[] args) {
        final DequeUsingList deque = new DequeUsingList();
        deque.addFront(2);
        deque.addRear(3);
        System.out.println(deque.removeFront());
    }
}
