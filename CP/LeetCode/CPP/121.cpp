// 121. Best Time to Buy and Sell Stock

#include <algorithm>
#include <cassert>
#include <vector>

class Solution
{
public:
    int maxProfit(std::vector<int> &prices)
    {
        int minimum = prices[0];
        int profit = 0;
        for (int i = 1; i < static_cast<int>(prices.size()); i++)
        {
            profit = std::max(profit, prices[i] - minimum);
            minimum = std::min(minimum, prices[i]);
        }
        return profit;
    }
};

int main()
{
    Solution solution;
    std::vector<int> prices = {7, 1, 5, 3, 6, 4};
    assert(solution.maxProfit(prices) == 5);
}
