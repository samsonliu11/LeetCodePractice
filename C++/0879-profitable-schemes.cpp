// Time: O(g * n * minProfit) for g groups
// Space: O(n * minProfit)
// Topic: Dynamic Programming, Knapsack
class Solution {
public:
    int profitableSchemes(int n, int minProfit, vector<int>& group, vector<int>& profit) {
        constexpr int kMod = 1'000'000'007;
        // ways[m][p] counts schemes using at most m members, with profit capped at minProfit.
        vector<vector<int>> ways(n + 1, vector<int>(minProfit + 1, 0));
        for (vector<int>& row : ways) row[0] = 1;
        for (size_t crime = 0; crime < group.size(); ++crime) {
            for (int members = n; members >= group[crime]; --members) {
                for (int earned = minProfit; earned >= 0; --earned) {
                    const int before = max(0, earned - profit[crime]);
                    ways[members][earned] =
                        (ways[members][earned] + ways[members - group[crime]][before]) % kMod;
                }
            }
        }
        return ways[n][minProfit];
    }
};
