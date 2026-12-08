import java.util.Arrays;

final class ReverseArray {
    public static int[] reverse(final int[] values) {
        for (int left = 0, right = values.length - 1; left < right; left++, right--) {
            final int temporary = values[left];
            values[left] = values[right];
            values[right] = temporary;
        }
        return values;
    }

    public static void main(final String[] args) {
        System.out.println(Arrays.toString(reverse(new int[] {1, 2, 3, 4, 5})));
    }
}
