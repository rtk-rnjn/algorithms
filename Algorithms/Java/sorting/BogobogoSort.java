import java.util.Random;

final class BogobogoSort {
    public static void sort(final int[] values) {
        final Random random = new Random();
        while (!isSorted(values)) {
            for (int i = values.length - 1; i > 0; i--) {
                final int other = random.nextInt(i + 1);
                final int temporary = values[i];
                values[i] = values[other];
                values[other] = temporary;
            }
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
