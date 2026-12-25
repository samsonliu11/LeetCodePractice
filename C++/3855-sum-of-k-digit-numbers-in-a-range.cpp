// Time: O(log k)
// Space: O(1)
// Topic: Math, Modular Arithmetic, Combinatorics
class Solution {
public:
    int sumOfNumbers(int l, int r, int k) {
        const long long choices = r - l + 1, digits = (l + r) * choices / 2;
        // Each digit appears at each place in choices^(k - 1) numbers; places add up to 11...1.
        const long long places = (power(10, k) - 1 + kMod) * power(9, kMod - 2) % kMod;
        return static_cast<int>(digits * power(choices, k - 1) % kMod * places % kMod);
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
