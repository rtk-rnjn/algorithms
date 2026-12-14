// 217. Contains Duplicate

import java.util.HashSet;
import java.util.Set;

final class Solution {
    public boolean containsDuplicate(final int[] nums) {
        final Set<Integer> values = new HashSet<>();
        for (final int num : nums) {
            if (!values.add(num)) {
                return true;
            }
        }
        return false;
    }
}
