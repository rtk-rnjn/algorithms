final class FahrenheitToCelsius {
    public static double convert(final double fahrenheit) {
        return (fahrenheit - 32) * 5 / 9;
    }

    public static void main(final String[] args) {
        System.out.println(convert(77));
    }
}
