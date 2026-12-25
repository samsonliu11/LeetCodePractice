// Time: O(n * m)
// Space: O(n + m)
// Topic: Dynamic Programming, Palindrome, String
class Solution {
public:
    int longestPalindrome(string s, string t) {
        const int n = s.size(), m = t.size();
        // starting[i]: longest palindrome of s beginning at i; ending[j]: longest of t ending before j.
        const auto starts = [](const string& text) {
            const int size = text.size();
            vector<int> longest(size + 1);
            for (int centre = 0; centre < 2 * size - 1; ++centre) {
                for (int l = centre / 2, r = l + centre % 2; l >= 0 && r < size && text[l] == text[r]; --l, ++r) {
                    longest[l] = max(longest[l], r - l + 1);
                }
            }
            return longest;
        };
        const auto starting = starts(s);
        auto ending = starts(string(t.rbegin(), t.rend()));
        reverse(ending.begin(), ending.end());
        int best = max(*max_element(starting.begin(), starting.end()), *max_element(ending.begin(), ending.end()));
        // mirrored[j]: longest stretch of s ending at i that reads backwards from t[j] on.
        vector<int> mirrored(m + 1);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                mirrored[j] = s[i] == t[j] ? mirrored[j + 1] + 1 : 0;
                if (mirrored[j]) best = max(best, 2 * mirrored[j] + max(starting[i + 1], ending[j]));
            }
        }
        return best;
    }
};
