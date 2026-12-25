// Time: O(min(k, n - k) + log n)
// Space: O(1)
// Topic: Combinatorics, Math
class Solution {
public:
    int countGoodArrays(int n, int m, int k) {
        // Choose the k equal borders; every other border switches to one of m - 1 values.
        long long above = 1, below = 1;
        for (int i = 1; i <= min(k, n - 1 - k); ++i) {
            above = above * (n - i) % kMod;
            below = below * i % kMod;
        }
        const long long places = above * power(below, kMod - 2) % kMod;
        return static_cast<int>(places * m % kMod * power(m - 1, n - 1 - k) % kMod);
    }

private:
    static constexpr int kMod = 1'000'000'007;

    static long long power(long long base, int exponent) {
        long long result = 1;
        for (; exponent; exponent >>= 1, base = base * base % kMod) {
            if (exponent & 1) result = result * base % kMod;
        }
        return result;
    }
};
