// Time: O(n)
// Space: O(n)
// Topic: Combinatorics, Math
class Solution {
public:
    int numberOfSequence(int n, vector<int>& sick) {
        constexpr long long kMod = 1'000'000'007;
        const auto power = [](long long base, long long exponent) {
            long long result = 1;
            for (; exponent; exponent >>= 1, base = base * base % kMod) {
                if (exponent & 1) result = result * base % kMod;
            }
            return result;
        };
        vector<long long> factorial(n + 1, 1);
        for (int i = 1; i <= n; ++i) factorial[i] = factorial[i - 1] * i % kMod;
        const int m = sick.size();
        long long ways = factorial[n - m], divisor = factorial[sick[0]] * factorial[n - 1 - sick[m - 1]] % kMod;
        long long choices = 0;
        for (int i = 1; i < m; ++i) {
            const int gap = sick[i] - sick[i - 1] - 1;
            divisor = divisor * factorial[gap] % kMod;
            // Inside a gap each step but the last picks one of two ends.
            choices += max(gap - 1, 0);
        }
        return static_cast<int>(ways * power(divisor, kMod - 2) % kMod * power(2, choices) % kMod);
    }
};
