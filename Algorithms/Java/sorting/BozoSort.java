import java.util.Random;

final class BozoSort {
    public static void sort(final int[] values) {
        final Random random = new Random();
        while (!isSorted(values)) {
            final int left = random.nextInt(values.length);
            final int right = random.nextInt(values.length);
            final int temporary = values[left];
            values[left] = values[right];
            values[right] = temporary;
        }
    }

    private static boolean isSorted(final int[] values) {
        for (int i = 1; i < values.length; i++) {
            if (values[i - 1] > values[i]) {
                return false;
            }
        }
        return true;
    }

    public static void main(final String[] args) {
        final int[] values = {2, 1};
        sort(values);
        System.out.println(java.util.Arrays.toString(values));
    }
}
