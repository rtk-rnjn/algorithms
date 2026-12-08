import java.util.ArrayList;

final class StackUsingList {
    private final ArrayList<Integer> items = new ArrayList<>();

    public void push(final int value) {
        items.add(value);
    }

    public int pop() {
        if (items.isEmpty()) {
            throw new IllegalStateException("stack is empty");
        }
        return items.remove(items.size() - 1);
    }

    public static void main(final String[] args) {
        final StackUsingList stack = new StackUsingList();
        stack.push(2);
        stack.push(4);
        System.out.println(stack.pop());
    }
}
