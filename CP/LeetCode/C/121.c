// 121. Best Time to Buy and Sell Stock

#include <assert.h>

int maxProfit(int *prices, int prices_size)
{
    int minimum = prices[0];
    int profit = 0;
    for (int i = 1; i < prices_size; i++)
    {
        int gain = prices[i] - minimum;
        profit = gain > profit ? gain : profit;
        minimum = prices[i] < minimum ? prices[i] : minimum;
    }
    return profit;
}

int main(void)
{
    int prices[] = {7, 1, 5, 3, 6, 4};
    assert(maxProfit(prices, 6) == 5);
    return 0;
}
