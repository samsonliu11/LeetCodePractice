// Time: O(n^2)
// Space: O(n)
// Topic: Dynamic Programming, Knapsack
class Solution {
public:
    int paintWalls(vector<int>& cost, vector<int>& time) {
        const int n = cost.size();
        // least[w]: cheapest paid walls that account for at least w walls.
        vector<int> least(n + 1, 1e9);
        least[0] = 0;
        for (int i = 0; i < n; ++i) {
            // Paying for a wall also frees time[i] others.
            for (int walls = n; walls > 0; --walls) {
                least[walls] = min(least[walls], least[max(walls - time[i] - 1, 0)] + cost[i]);
            }
        }
        return least[n];
    }
};
