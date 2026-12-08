final class LCM {
    public static int lcm(final int left, final int right) {
        if (left == 0 || right == 0) {
            return 0;
        }
        return Math.abs(left / gcd(left, right) * right);
    }

    private static int gcd(final int left, final int right) {
        int first = left;
        int second = right;
        while (second != 0) {
            final int remainder = first % second;
            first = second;
            second = remainder;
        }
        return Math.abs(first);
    }

    public static void main(final String[] args) {
        System.out.println(lcm(12, 18));
    }
}
