import java.util.List;

final class Solution {
    public int minimumTotal(final List<List<Integer>> triangle) {
        final int[] totals = new int[triangle.size()];
        for (int row = triangle.size() - 1; row >= 0; row--) {
            final List<Integer> values = triangle.get(row);
            for (int column = 0; column < values.size(); column++) {
                if (row == triangle.size() - 1) {
                    totals[column] = values.get(column);
                } else {
                    totals[column] = values.get(column) + Math.min(totals[column], totals[column + 1]);
                }
            }
        }
        return totals[0];
    }
}
