final class ArrayListStructure {
    private int[] items = new int[4];
    private int size;

    public void add(final int value) {
        if (size == items.length) {
            final int[] expanded = new int[items.length * 2];
            System.arraycopy(items, 0, expanded, 0, size);
            items = expanded;
        }
        items[size++] = value;
    }

    public int get(final int index) {
        checkIndex(index);
        return items[index];
    }

    public int remove(final int index) {
        checkIndex(index);
        final int value = items[index];
        System.arraycopy(items, index + 1, items, index, size - index - 1);
        size--;
        return value;
    }

    private void checkIndex(final int index) {
        if (index < 0 || index >= size) {
            throw new IndexOutOfBoundsException("index out of range");
        }
    }

    public int size() {
        return size;
    }

    public static void main(final String[] args) {
        final ArrayListStructure values = new ArrayListStructure();
        values.add(10);
        values.add(20);
        System.out.println(values.get(1));
    }
}
