final class CelsiusToFahrenheit {
    public static double convert(final double celsius) {
        return celsius * 9 / 5 + 32;
    }

    public static void main(final String[] args) {
        System.out.println(convert(25));
    }
}
