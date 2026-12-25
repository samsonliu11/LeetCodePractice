// Time: O(45 n)
// Space: O(1)
// Topic: Dynamic Programming, Counting, Number Theory
class Solution {
public:
    long long countSubstrings(string s) {
        // count[d][r]: substrings ending here with remainder r modulo d.
        long long count[10][9] = {}, total = 0;
        for (const char c : s) {
            const int digit = c - '0';
            for (int d = 1; d <= 9; ++d) {
                long long next[9] = {};
                for (int r = 0; r < d; ++r) next[(10 * r + digit) % d] += count[d][r];
                ++next[digit % d];
                copy(next, next + d, count[d]);
            }
            if (digit) total += count[digit][0];
        }
        return total;
    }
};
