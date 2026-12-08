import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

final class NonCommon {
    public static List<Integer> find(final int[] first, final int[] second) {
        final int[] left = first.clone();
        final int[] right = second.clone();
        Arrays.sort(left);
        Arrays.sort(right);
        final List<Integer> values = new ArrayList<>();
        int i = 0;
        int j = 0;
        while (i < left.length && j < right.length) {
            if (left[i] < right[j]) {
                values.add(left[i++]);
            } else if (left[i] > right[j]) {
                values.add(right[j++]);
            } else {
                i++;
                j++;
            }
        }
        while (i < left.length) {
            values.add(left[i++]);
        }
        while (j < right.length) {
            values.add(right[j++]);
        }
        return values;
    }

    public static void main(final String[] args) {
        System.out.println(find(new int[] {1, 2, 3, 4}, new int[] {2, 4, 6}));
    }
}
