// 121. Best Time to Buy and Sell Stock

final class Solution {
    public int maxProfit(final int[] prices) {
        int minimum = prices[0];
        int profit = 0;
        for (int i = 1; i < prices.length; i++) {
            profit = Math.max(profit, prices[i] - minimum);
            minimum = Math.min(minimum, prices[i]);
        }
        return profit;
    }
}
