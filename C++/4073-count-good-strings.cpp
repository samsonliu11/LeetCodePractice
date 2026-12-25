// Time: O(log n)
// Space: O(1)
// Topic: Math, Combinatorics, Divide and Conquer
class Solution {
public:
    int countGoodStrings(long long n) {
        // Good strings are those whose runs are all odd: twice the compositions into odd parts.
        long long a = 0, b = 1;
        for (int bit = 62 - __builtin_clzll(n) + 1; bit >= 0; --bit) {
            // (a, b) = (F(m), F(m + 1)) becomes the pair for 2m, or for 2m + 1.
            const long long even = a * ((2 * b - a + kMod) % kMod) % kMod, odd = (a * a + b * b) % kMod;
            a = n >> bit & 1 ? odd : even;
            b = n >> bit & 1 ? (even + odd) % kMod : odd;
        }
        return static_cast<int>(2 * a % kMod);
    }

private:
    static constexpr long long kMod = 1'000'000'007;
};
