final class Solution {
    public boolean isArraySpecial(final int[] values) {
        for (int i = 1; i < values.length; i++) {
            if ((values[i] & 1) == (values[i - 1] & 1)) {
                return false;
            }
        }
        return true;
    }
}
