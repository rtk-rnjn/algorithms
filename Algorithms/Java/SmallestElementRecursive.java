final class SmallestElementRecursive {
    public static int find(final int[] values) {
        if (values.length == 0) {
            throw new IllegalArgumentException("values must not be empty");
        }
        return find(values, 1, values[0]);
    }

    private static int find(final int[] values, final int index, final int smallest) {
        if (index == values.length) {
            return smallest;
        }
        return find(values, index + 1, Math.min(smallest, values[index]));
    }

    public static void main(final String[] args) {
        System.out.println(find(new int[] {5, 2, 8, 1, 4}));
    }
}
