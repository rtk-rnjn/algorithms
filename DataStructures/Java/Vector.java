final class Vector {
    private int[] items;
    private int size;

    Vector(final int initialCapacity) {
        if (initialCapacity <= 0) {
            throw new IllegalArgumentException("capacity must be positive");
        }
        items = new int[initialCapacity];
    }

    public void add(final int value) {
        if (size == items.length) {
            final int[] expanded = new int[items.length * 2];
            System.arraycopy(items, 0, expanded, 0, size);
            items = expanded;
        }
        items[size++] = value;
    }

    public int get(final int index) {
        if (index < 0 || index >= size) {
            throw new IndexOutOfBoundsException("index out of range");
        }
        return items[index];
    }

    public int size() {
        return size;
    }

    public static void main(final String[] args) {
        final Vector vector = new Vector(2);
        vector.add(3);
        vector.add(5);
        vector.add(7);
        System.out.println(vector.get(2));
    }
}
