# 121. Best Time to Buy and Sell Stock


class Solution:
    def maxProfit(self, prices: list[int]) -> int:
        minimum = prices[0]
        profit = 0
        for price in prices[1:]:
            profit = max(profit, price - minimum)
            minimum = min(minimum, price)
        return profit


if __name__ == "__main__":
    assert Solution().maxProfit([7, 1, 5, 3, 6, 4]) == 5
