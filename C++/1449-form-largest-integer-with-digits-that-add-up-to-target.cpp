// Time: O(target) for nine digits
// Space: O(target)
// Topic: Dynamic Programming, Greedy, Knapsack
class Solution {
public:
    string largestNumber(vector<int>& cost, int target) {
        // most[t]: most digits that cost exactly t, or negative if there are none.
        vector<int> most(target + 1, INT_MIN / 2);
        most[0] = 0;
        for (int total = 1; total <= target; ++total) {
            for (int price : cost) {
                if (price <= total) most[total] = max(most[total], most[total - price] + 1);
            }
        }
        if (most[target] < 0) return "0";
        // More digits always win; then take the largest digit that keeps the count possible.
        string number;
        for (int digit = 9; digit >= 1; --digit) {
            const int price = cost[digit - 1];
            while (price <= target && most[target] == most[target - price] + 1) {
                number += static_cast<char>('0' + digit);
                target -= price;
            }
        }
        return number;
    }
};
