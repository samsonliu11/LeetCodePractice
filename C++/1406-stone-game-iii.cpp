// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming, Game Theory
class Solution {
public:
    string stoneGameIII(vector<int>& stoneValue) {
        // lead[t]: best score difference for the player who moves t + 1 stones further on.
        array<int, 3> lead{};
        for (int i = static_cast<int>(stoneValue.size()) - 1; i >= 0; --i) {
            int taken = 0, best = INT_MIN;
            for (int t = 0; t < 3 && i + t < static_cast<int>(stoneValue.size()); ++t) {
                taken += stoneValue[i + t];
                best = max(best, taken - lead[t]);
            }
            lead = {best, lead[0], lead[1]};
        }
        return lead[0] > 0 ? "Alice" : lead[0] < 0 ? "Bob" : "Tie";
    }
};
