// Time: O(n * m * k)
// Space: O(m * k)
// Topic: Dynamic Programming, Prefix Sum, Counting
class Solution {
public:
    int numOfArrays(int n, int m, int k) {
        constexpr int mod = 1000000007;
        // ways[r][v]: arrays of the current length with maximum v that has changed r times.
        vector<vector<long long>> ways(k + 1, vector<long long>(m + 1));
        ways[0][0] = 1;
        for (int length = 1; length <= n; ++length) {
            // Descending r leaves ways[r - 1] at the previous length.
            for (int r = k; r >= 0; --r) {
                long long lower = 0;
                for (int v = 0; v <= m; ++v) {
                    // Append any number up to the maximum, or raise a lower maximum to v.
                    ways[r][v] = (ways[r][v] * v + lower) % mod;
                    if (r > 0) lower += ways[r - 1][v];
                }
            }
        }
        return static_cast<int>(accumulate(ways[k].begin(), ways[k].end(), 0LL) % mod);
    }
};
