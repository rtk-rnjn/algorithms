final class LargestElement {
    public static int find(final int[] values) {
        if (values.length == 0) {
            throw new IllegalArgumentException("values must not be empty");
        }
        int largest = values[0];
        for (int value : values) {
            largest = Math.max(largest, value);
        }
        return largest;
    }

    public static void main(final String[] args) {
        System.out.println(find(new int[] {-1, -11, 5, 6, 7, 9}));
    }
}
