// Time: O(log^2 n)
// Space: O(1)
// Topic: Math, Binary Search
class Solution {
public:
    string smallestGoodBase(string n) {
        const long long value = stoll(n);
        // More digits mean a smaller base; m + 1 ones in base 2 already need 2^m <= value.
        for (int m = 62 - __builtin_clzll(value) + 1; m > 1; --m) {
            // base^m < value < (base + 1)^m leaves the integer part of the m-th root only.
            const auto guess = static_cast<long long>(pow(static_cast<double>(value), 1.0 / m));
            for (long long base = max(2LL, guess - 1); base <= guess + 1; ++base) {
                __int128 repunit = 1;
                for (int i = 0; i < m && repunit <= value; ++i) repunit = repunit * base + 1;
                if (repunit == value) return to_string(base);
            }
        }
        return to_string(value - 1);
    }
};
