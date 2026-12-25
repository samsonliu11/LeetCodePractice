// Time: O(n)
// Space: O(1) excluding the output
// Topic: Greedy, String
class Solution {
public:
    string smallestBeautifulString(string s, int k) {
        const int n = s.size();
        // Palindromes always contain one of length 2 or 3, so two predecessors matter.
        const auto raise = [&](int i) {
            while ((i > 0 && s[i] == s[i - 1]) || (i > 1 && s[i] == s[i - 2])) ++s[i];
            return s[i] < 'a' + k;
        };
        for (int i = n - 1; i >= 0; --i) {
            ++s[i];
            if (!raise(i)) continue;
            // The tail can always be completed with the first three letters.
            for (int j = i + 1; j < n; ++j) {
                s[j] = 'a';
                raise(j);
            }
            return s;
        }
        return "";
    }
};
