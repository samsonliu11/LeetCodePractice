// Time:  O(m * n)
// Space: O(n)
// Topic: Dynamic Programming

// dp[i][j]: s[i:] matches p[j:]; rows are rolled from i = m down to 0.
class Solution {
public:
    bool isMatch(string s, string p) {
        const int m = s.size(), n = p.size();
        vector<char> next(n + 1, false), cur(n + 1, false);
        for (int i = m; i >= 0; --i) {
            cur[n] = (i == m);
            for (int j = n - 1; j >= 0; --j) {
                const bool first = i < m && (p[j] == s[i] || p[j] == '.');
                if (j + 1 < n && p[j + 1] == '*') {
                    cur[j] = cur[j + 2] || (first && next[j]);
                } else {
                    cur[j] = first && next[j + 1];
                }
            }
            swap(cur, next);
        }
        return next[0];
    }
};
