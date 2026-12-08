final class Solution {
    public int majorityElement(final int[] values) {
        int candidate = 0;
        int votes = 0;
        for (int value : values) {
            if (votes == 0) {
                candidate = value;
            }
            votes += value == candidate ? 1 : -1;
        }
        return candidate;
    }
}
