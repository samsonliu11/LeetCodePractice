// Time: O(n^2)
// Space: O(n)
// Topic: Dynamic Programming, Counting, String
class Solution {
public:
    int countWinningSequences(string s) {
        constexpr int kMod = 1'000'000'007;
        const int n = s.size();
        // Each creature beats the previous one in this cyclic order.
        const string order = "FWE";
        // ways[c][lead + n]: Bob's sequences ending with creature c, by his lead.
        vector<vector<int>> ways(3, vector<int>(2 * n + 3));
        for (int i = 0; i < n; ++i) {
            const int alice = order.find(s[i]);
            vector<vector<int>> next(3, vector<int>(2 * n + 3));
            for (int bob = 0; bob < 3; ++bob) {
                const int gain = bob == alice ? 0 : bob == (alice + 1) % 3 ? 1 : -1;
                if (i == 0) {
                    next[bob][n + 1 + gain] = 1;
                    continue;
                }
                const auto &a = ways[(bob + 1) % 3], &b = ways[(bob + 2) % 3];
                for (int lead = n + 1 - i; lead <= n + 1 + i; ++lead) next[bob][lead + gain] = (a[lead] + b[lead]) % kMod;
            }
            ways.swap(next);
        }
        long long total = 0;
        for (const auto& row : ways) total = accumulate(row.begin() + n + 2, row.end(), total);
        return static_cast<int>(total % kMod);
    }
};
