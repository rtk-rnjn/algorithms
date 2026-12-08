final class BinaryToDecimal {
    public static long convert(final String binary) {
        if (!binary.matches("[01]+")) {
            throw new IllegalArgumentException("value must contain binary digits");
        }
        return Long.parseLong(binary, 2);
    }

    public static void main(final String[] args) {
        System.out.println(convert("10101"));
    }
}
