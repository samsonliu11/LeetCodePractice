// Time: O(n^3 log n)
// Space: O(n^2)
// Topic: Dynamic Programming, String, Number Theory
class Solution {
public:
    int minimumChanges(string s, int k) {
        const int n = s.size();
        constexpr int kFar = 1e6;
        // cost[l][r]: changes that turn s[l..r) into a semi-palindrome.
        vector<vector<int>> cost(n, vector<int>(n + 1, kFar));
        for (int d = 1; d < n; ++d) {
            for (int size = 2 * d; size <= n; size += d) {
                for (int l = 0; l + size <= n; ++l) {
                    int changes = 0;
                    // Blocks of length d mirror each other; every group reads one offset per block.
                    for (int low = l, high = l + size - d; low < high; low += d, high -= d) {
                        for (int i = 0; i < d; ++i) changes += s[low + i] != s[high + i];
                    }
                    cost[l][l + size] = min(cost[l][l + size], changes);
                }
            }
        }
        vector<int> best(n + 1, kFar);
        best[0] = 0;
        for (int part = 0; part < k; ++part) {
            for (int end = n; end >= 0; --end) {
                int least = kFar;
                for (int start = 0; start < end; ++start) least = min(least, best[start] + cost[start][end]);
                best[end] = least;
            }
        }
        return best[n];
    }
};
