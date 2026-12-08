final class FactorialRecursive {
    public static long factorial(final int value) {
        if (value < 0) {
            throw new IllegalArgumentException("value must not be negative");
        }
        if (value < 2) {
            return 1;
        }
        return value * factorial(value - 1);
    }

    public static void main(final String[] args) {
        System.out.println(factorial(5));
    }
}
