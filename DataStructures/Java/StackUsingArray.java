final class StackUsingArray {
    private final int[] items;
    private int size;

    StackUsingArray(final int capacity) {
        if (capacity <= 0) {
            throw new IllegalArgumentException("capacity must be positive");
        }
        items = new int[capacity];
    }

    public void push(final int value) {
        if (size == items.length) {
            throw new IllegalStateException("stack is full");
        }
        items[size++] = value;
    }

    public int pop() {
        if (size == 0) {
            throw new IllegalStateException("stack is empty");
        }
        return items[--size];
    }

    public static void main(final String[] args) {
        final StackUsingArray stack = new StackUsingArray(3);
        stack.push(9);
        System.out.println(stack.pop());
    }
}
