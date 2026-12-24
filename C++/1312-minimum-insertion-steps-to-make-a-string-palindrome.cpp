// Time: O(n^2)
// Space: O(n)
// Topic: Dynamic Programming, String
class Solution {
public:
    int minInsertions(string s) {
        const int n = s.size();
        // insertions[j] describes s[i..j] for the current i.
        vector<int> insertions(n);
        for (int i = n - 2; i >= 0; --i) {
            int inner = 0;
            for (int j = i + 1; j < n; ++j) {
                const int below = insertions[j];
                insertions[j] = s[i] == s[j] ? inner : 1 + min(below, insertions[j - 1]);
                inner = below;
            }
        }
        return insertions[n - 1];
    }
};
