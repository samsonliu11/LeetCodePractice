// Time: O(m * n)
// Space: O(n)
// Topic: Dynamic Programming, String
class Solution {
public:
    bool isMatch(string s, string p) {
        const size_t n = p.size();
        // current[j] tells whether the first i characters of s match the first j of p.
        vector<char> previous(n + 1, false), current(n + 1, false);
        for (size_t i = 0; i <= s.size(); ++i) {
            current[0] = i == 0;
            for (size_t j = 1; j <= n; ++j) {
                if (p[j - 1] == '*') {
                    const bool repeats = i > 0 && accepts(p[j - 2], s[i - 1]) && previous[j];
                    current[j] = current[j - 2] || repeats;
                } else {
                    current[j] = i > 0 && accepts(p[j - 1], s[i - 1]) && previous[j - 1];
                }
            }
            swap(previous, current);
        }
        return previous[n];
    }

private:
    static bool accepts(char pattern, char letter) { return pattern == '.' || pattern == letter; }
};
