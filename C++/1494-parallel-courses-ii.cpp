// Time: O(3^n)
// Space: O(2^n)
// Topic: Bitmask DP

class Solution {
public:
    int minNumberOfSemesters(int n, vector<vector<int>>& relations, int k) {
        vector<int> pre(n, 0);
        for (const auto& r : relations) pre[r[1] - 1] |= 1 << (r[0] - 1);
        const int full = (1 << n) - 1;
        vector<int> dp(1 << n, INT_MAX);
        dp[0] = 0;
        for (int mask = 0; mask < full; ++mask) {
            if (dp[mask] == INT_MAX) continue;
            int avail = 0;
            for (int c = 0; c < n; ++c) {
                if (!(mask >> c & 1) && (pre[c] & mask) == pre[c]) avail |= 1 << c;
            }
            // Taking fewer than k available courses never helps, so take all or exactly k.
            if (__builtin_popcount(avail) <= k) {
                dp[mask | avail] = min(dp[mask | avail], dp[mask] + 1);
                continue;
            }
            for (int sub = avail; sub; sub = (sub - 1) & avail) {
                if (__builtin_popcount(sub) == k) dp[mask | sub] = min(dp[mask | sub], dp[mask] + 1);
            }
        }
        return dp[full];
    }
};
