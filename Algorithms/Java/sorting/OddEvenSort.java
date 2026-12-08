import java.util.Arrays;

final class OddEvenSort {
    public static void oddEvenSort(final int[] values) {
        boolean sorted = false;
        while (!sorted) {
            sorted = true;
            for (int i = 1; i + 1 < values.length; i += 2) {
                if (values[i] > values[i + 1]) {
                    swap(values, i, i + 1);
                    sorted = false;
                }
            }
            for (int i = 0; i + 1 < values.length; i += 2) {
                if (values[i] > values[i + 1]) {
                    swap(values, i, i + 1);
                    sorted = false;
                }
            }
        }
    }

    private static void swap(final int[] values, final int left, final int right) {
        final int temporary = values[left];
        values[left] = values[right];
        values[right] = temporary;
    }

    public static void main(final String[] args) {
        final int[] values = {5, 3, 2, 4, 1};
        oddEvenSort(values);
        System.out.println(Arrays.toString(values));
    }
}
