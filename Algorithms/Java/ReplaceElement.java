final class ReplaceElement {
    public static int replace(final int[] values, final int target, final int replacement) {
        int count = 0;
        for (int i = 0; i < values.length; i++) {
            if (values[i] == target) {
                values[i] = replacement;
                count++;
            }
        }
        return count;
    }

    public static void main(final String[] args) {
        final int[] values = {1, 2, 3, 4, 3};
        System.out.println(replace(values, 3, 7));
    }
}
