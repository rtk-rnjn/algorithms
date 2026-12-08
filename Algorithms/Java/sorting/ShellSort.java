import java.util.Arrays;

final class ShellSort {
    public static void shellSort(final int[] values) {
        for (int gap = values.length / 2; gap > 0; gap /= 2) {
            for (int i = gap; i < values.length; i++) {
                final int value = values[i];
                int j = i;
                while (j >= gap && values[j - gap] > value) {
                    values[j] = values[j - gap];
                    j -= gap;
                }
                values[j] = value;
            }
        }
    }

    public static void main(final String[] args) {
        final int[] values = {12, 34, 54, 2, 3};
        shellSort(values);
        System.out.println(Arrays.toString(values));
    }
}
