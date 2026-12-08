final class SumOfElements {
    public static int sum(final int[] values) {
        int total = 0;
        for (int value : values) {
            total += value;
        }
        return total;
    }

    public static void main(final String[] args) {
        System.out.println(sum(new int[] {2, 13, 14, 3, 5}));
    }
}
