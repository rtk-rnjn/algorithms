final class SecondLargest {
    public static int find(final int[] values) {
        Integer largest = null;
        Integer second = null;
        for (int value : values) {
            if (largest == null || value > largest) {
                if (largest == null || value != largest) {
                    second = largest;
                }
                largest = value;
            } else if (value != largest && (second == null || value > second)) {
                second = value;
            }
        }
        if (second == null) {
            throw new IllegalArgumentException("two distinct values are required");
        }
        return second;
    }

    public static void main(final String[] args) {
        System.out.println(find(new int[] {4, 5, 6, 7, 45, 8, 9, 8}));
    }
}
