// Time: O(b) for b = 50 bits
// Space: O(b)
// Topic: Combinatorics, Bit Manipulation, Math
class Solution {
public:
    long long nthSmallest(long long n, int k) {
        constexpr int kBits = 50;
        // choose[j]: ways to place j ones in the bits below the current one.
        vector<long long> choose(kBits + 2);
        choose[0] = 1;
        for (int i = 0; i < kBits; ++i) {
            for (int j = i + 1; j > 0; --j) choose[j] += choose[j - 1];
        }
        long long result = 0;
        for (int bit = kBits - 1; bit >= 0; --bit) {
            // Undo one row of Pascal's triangle.
            for (int j = 1; j <= kBits; ++j) choose[j] -= choose[j - 1];
            // Numbers with this bit clear come first.
            if (k > 0 && n > choose[k]) {
                n -= choose[k--];
                result |= 1LL << bit;
            }
        }
        return result;
    }
};
