// Time: O(k * s) for s coins
// Space: O(k)
// Topic: Dynamic Programming, Prefix Sum
class Solution {
public:
    int maxValueOfCoins(vector<vector<int>>& piles, int k) {
        // best[c]: most valuable c coins from the piles so far, holding `seen` coins (at most k).
        vector<int> best(k + 1);
        int seen = 0;
        for (const auto& pile : piles) {
            const int size = pile.size();
            seen = min(k, seen + size);
            // Descending counts leave smaller entries free of the current pile.
            for (int coins = seen; coins > 0; --coins) {
                int value = 0;
                for (int taken = 1; taken <= min(size, coins); ++taken) {
                    value += pile[taken - 1];
                    best[coins] = max(best[coins], best[coins - taken] + value);
                }
            }
        }
        return best[k];
    }
};
