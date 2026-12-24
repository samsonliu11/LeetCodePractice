// Time: O(n^2)
// Space: O(n)
// Topic: Dynamic Programming, String
class Solution {
public:
    int minCut(string s) {
        const int n = s.size();
        // pieces[i] is the fewest palindromes that partition the first i characters.
        vector<int> pieces(n + 1, n);
        pieces[0] = 0;
        for (int center = 0; center < n; ++center) {
            // Prefixes ending at or before the center are final when it is expanded.
            for (int parity = 0; parity < 2; ++parity) {
                for (int left = center, right = center + parity; left >= 0 && right < n && s[left] == s[right];
                     --left, ++right) {
                    pieces[right + 1] = min(pieces[right + 1], pieces[left] + 1);
                }
            }
        }
        return pieces[n] - 1;
    }
};
