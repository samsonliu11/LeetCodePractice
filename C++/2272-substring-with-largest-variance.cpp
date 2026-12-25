// Time: O(a * n) for alphabet size a
// Space: O(a^2)
// Topic: Dynamic Programming, String, Enumeration
class Solution {
public:
    int largestVariance(string s) {
        // For more[x] minus less[y]: free ignores whether y occurred, tied requires it.
        int free[26][26] = {}, tied[26][26], best = 0;
        for (auto& row : tied) fill(begin(row), end(row), INT_MIN / 2);
        for (const char letter : s) {
            const int c = letter - 'a';
            for (int other = 0; other < 26; ++other) {
                if (other == c) continue;
                ++free[c][other];
                best = max(best, ++tied[c][other]);
                tied[other][c] = free[other][c] - 1;
                free[other][c] = max(tied[other][c], 0);
                best = max(best, tied[other][c]);
            }
        }
        return best;
    }
};
