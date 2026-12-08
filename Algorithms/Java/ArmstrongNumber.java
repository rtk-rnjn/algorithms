final class ArmstrongNumber {
    public static boolean isArmstrong(final int value) {
        if (value < 0) {
            return false;
        }
        final String digits = String.valueOf(value);
        long sum = 0;
        for (int i = 0; i < digits.length(); i++) {
            sum += (long) Math.pow(digits.charAt(i) - '0', digits.length());
        }
        return sum == value;
    }

    public static void main(final String[] args) {
        System.out.println(isArmstrong(153));
    }
}
