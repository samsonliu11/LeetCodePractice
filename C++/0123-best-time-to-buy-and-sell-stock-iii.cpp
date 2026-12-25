// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        // Best balance after the first purchase, first sale, second purchase and second sale.
        int bought = INT_MIN, sold = 0, bought_again = INT_MIN, sold_again = 0;
        for (int price : prices) {
            // Same-day chaining only adds zero-profit trades, so in-place updates are safe.
            bought = max(bought, -price);
            sold = max(sold, bought + price);
            bought_again = max(bought_again, sold - price);
            sold_again = max(sold_again, bought_again + price);
        }
        return sold_again;
    }
};
