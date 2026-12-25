// Time: O(n^2 * d)
// Space: O(n)
// Topic: Dynamic Programming
class Solution {
public:
    int minDifficulty(vector<int>& jobDifficulty, int d) {
        const int n = jobDifficulty.size();
        if (n < d) return -1;
        constexpr int unreachable = INT_MAX / 2;
        // cost[i]: cheapest plan for the first i jobs in the days scheduled so far.
        vector<int> cost(n + 1, unreachable);
        cost[0] = 0;
        for (int day = 1; day <= d; ++day) {
            // Descending i reads only values of the previous day.
            for (int i = n; i >= 0; --i) {
                int hardest = 0, best = unreachable;
                for (int first = i - 1; first >= day - 1; --first) {
                    hardest = max(hardest, jobDifficulty[first]);
                    best = min(best, cost[first] + hardest);
                }
                cost[i] = best;
            }
        }
        return cost[n];
    }
};
