final class Factorial {
    public static long factorial(final int value) {
        if (value < 0) {
            throw new IllegalArgumentException("value must not be negative");
        }
        long result = 1;
        for (int factor = 2; factor <= value; factor++) {
            result *= factor;
        }
        return result;
    }

    public static void main(final String[] args) {
        System.out.println(factorial(5));
    }
}
