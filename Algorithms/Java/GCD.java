class GCD {
    public static int gcd(final int a, final int b) {
        if (b == 0) {
            return a;
        }

        return gcd(b, a % b);
    }

    public static void main(final String[] args) {
        System.out.println(gcd(48, 18)); // 6
        System.out.println(gcd(7, 5));   // 1
    }
}
