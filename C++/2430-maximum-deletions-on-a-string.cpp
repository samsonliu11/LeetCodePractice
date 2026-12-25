// Time: O(n^2)
// Space: O(n)
// Topic: Dynamic Programming, String
class Solution {
public:
    int deleteString(string s) {
        const int n = s.size();
        // common[j]: longest common prefix of the suffixes at i and j, updated as i decreases.
        vector<int> common(n + 1), best(n, 1);
        for (int i = n - 1; i >= 0; --i) {
            for (int j = i + 1; j < n; ++j) {
                common[j] = s[i] == s[j] ? common[j + 1] + 1 : 0;
                if (common[j] >= j - i) best[i] = max(best[i], best[j] + 1);
            }
        }
        return best[0];
    }
};
