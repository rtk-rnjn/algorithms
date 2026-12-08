final class SingleOccurrence {
    public static int find(final int[] values) {
        int result = 0;
        for (int value : values) {
            result ^= value;
        }
        return result;
    }

    public static void main(final String[] args) {
        System.out.println(find(new int[] {1, 2, 3, 2, 1}));
    }
}
