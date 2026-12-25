// Time: O(n^3)
// Space: O(n^2)
// Topic: Dynamic Programming, String, Intervals
class Solution {
public:
    string lexicographicallySmallestString(string s) {
        const int n = s.size();
        const auto pairs = [&](int a, int b) {
            const int gap = abs(s[a] - s[b]);
            return gap == 1 || gap == 25;
        };
        // gone[i][j]: s[i..j) can be removed completely.
        vector<vector<char>> gone(n + 1, vector<char>(n + 1));
        vector<string> best(n + 1);
        for (int i = n; i >= 0; --i) {
            gone[i][i] = 1;
            for (int j = i + 2; j <= n; j += 2) {
                // The first letter leaves together with s[k].
                for (int k = i + 1; k < j && !gone[i][j]; k += 2) {
                    gone[i][j] = gone[i + 1][k] && gone[k + 1][j] && pairs(i, k);
                }
            }
            if (i == n) continue;
            best[i] = s[i] + best[i + 1];
            for (int j = i + 2; j <= n; j += 2) {
                if (gone[i][j]) best[i] = min(best[i], best[j]);
            }
        }
        return best[0];
    }
};
