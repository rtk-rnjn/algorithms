// 119. Pascal's Triangle II

import java.util.ArrayList;
import java.util.List;

final class Solution {
    public List<Integer> getRow(final int rowIndex) {
        final List<Integer> row = new ArrayList<>();
        row.add(1);
        for (int i = 1; i <= rowIndex; i++) {
            for (int j = i - 1; j > 0; j--) {
                row.set(j, row.get(j) + row.get(j - 1));
            }
            row.add(1);
        }
        return row;
    }
}
