// Time: O(A * n^2) for alphabet size A
// Space: O(A * n)
// Topic: Dynamic Programming, String, Counting
class Solution {
public:
    int countPalindromicSubsequences(string s) {
        constexpr int kMod = 1000000007;
        const int n = s.size();
        // count[j][c]: distinct palindromes in s[i..j] that start and end with letter c.
        // total[j]: their sum over c, which partitions all palindromes without duplicates.
        vector<array<int, 4>> count(n);
        vector<int> total(n);
        for (int i = n - 1; i >= 0; --i) {
            const int letter = s[i] - 'a';
            int inner = 0;
            for (int j = i; j < n; ++j) {
                // Only palindromes framed by s[i] change when s[i] is prepended.
                int framed = 1;
                if (j > i) framed = s[j] == s[i] ? (inner + 2) % kMod : count[j - 1][letter];
                inner = total[j];
                total[j] = static_cast<int>((static_cast<long long>(total[j]) - count[j][letter] + framed + kMod) % kMod);
                count[j][letter] = framed;
            }
        }
        return total[n - 1];
    }
};
