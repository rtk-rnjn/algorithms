final class FastestInverseSquareRoot {
    public static float approximate(final float value) {
        if (value <= 0) {
            throw new IllegalArgumentException("value must be positive");
        }
        final float half = value * 0.5f;
        final int bits = Float.floatToIntBits(value);
        float estimate = Float.intBitsToFloat(0x5f3759df - (bits >>> 1));
        estimate *= 1.5f - half * estimate * estimate;
        return estimate;
    }

    public static void main(final String[] args) {
        System.out.println(approximate(4.0f));
    }
}
