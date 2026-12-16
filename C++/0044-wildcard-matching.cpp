// Time: O(m * n)
// Space: O(1)
// Topic: Greedy, Two Pointers

class Solution {
public:
    bool isMatch(string s, string p) {
        const int m = s.size(), n = p.size();
        int i = 0, j = 0;
        int star = -1, resume = 0;
        while (i < m) {
            if (j < n && (p[j] == '?' || p[j] == s[i])) {
                ++i;
                ++j;
            } else if (j < n && p[j] == '*') {
                star = j++;
                resume = i;
            } else if (star != -1) {
                // Backtrack only to the latest star; it can absorb whatever earlier stars could.
                j = star + 1;
                i = ++resume;
            } else {
                return false;
            }
        }
        while (j < n && p[j] == '*') ++j;
        return j == n;
    }
};
