import java.util.Arrays;

final class MoveByDPosition {
    public static void rotateLeft(final int[] values, final int distance) {
        if (values.length == 0) {
            return;
        }
        final int shift = Math.floorMod(distance, values.length);
        reverse(values, 0, shift - 1);
        reverse(values, shift, values.length - 1);
        reverse(values, 0, values.length - 1);
    }

    private static void reverse(final int[] values, final int start, final int end) {
        int left = start;
        int right = end;
        while (left < right) {
            final int temporary = values[left];
            values[left++] = values[right];
            values[right--] = temporary;
        }
    }

    public static void main(final String[] args) {
        final int[] values = {1, 2, 3, 4, 5};
        rotateLeft(values, 2);
        System.out.println(Arrays.toString(values));
    }
}
