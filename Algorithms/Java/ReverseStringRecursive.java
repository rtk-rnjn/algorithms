final class ReverseStringRecursive {
    public static String reverse(final String value) {
        if (value.length() < 2) {
            return value;
        }
        return value.charAt(value.length() - 1) + reverse(value.substring(0, value.length() - 1));
    }

    public static void main(final String[] args) {
        System.out.println(reverse("algorithm"));
    }
}
