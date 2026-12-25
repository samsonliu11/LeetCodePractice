// Time: O(k * sqrt(k))
// Space: O(k)
// Topic: Combinatorics, Dynamic Programming, Math
class Solution {
public:
    int kInversePairs(int n, int k) {
        constexpr long long mod = 1000000007;
        // The counts are the coefficients of (1 - x)(1 - x^2)...(1 - x^n) / (1 - x)^n.
        // series[j]: coefficient of x^j in 1 / (1 - x)^n, which is C(n - 1 + j, j).
        vector<long long> inverse(k + 2, 1), series(k + 1, 1);
        for (int j = 2; j <= k; ++j) inverse[j] = (mod - mod / j) * inverse[mod % j] % mod;
        for (int j = 1; j <= k; ++j) {
            series[j] = series[j - 1] * (n - 1 + j) % mod * inverse[j] % mod;
        }

        // The numerator counts sets of distinct parts up to n, with a sign for odd set sizes.
        vector<long long> numerator(k + 1), sets(k + 1);
        numerator[0] = sets[0] = 1;
        for (int parts = 1; parts <= n && parts * (parts + 1) / 2 <= k; ++parts) {
            vector<long long> next(k + 1);
            for (int sum = parts; sum <= k; ++sum) {
                // Add 1 to every part, perhaps after a new part 0, but never let a part exceed n.
                next[sum] = next[sum - parts] + sets[sum - parts];
                if (sum > n) next[sum] += mod - sets[sum - n - 1];
                next[sum] %= mod;
                numerator[sum] += parts % 2 ? mod - next[sum] : next[sum];
            }
            sets.swap(next);
        }
        long long ways = 0;
        for (int j = 0; j <= k; ++j) ways = (ways + numerator[j] % mod * series[k - j]) % mod;
        return static_cast<int>(ways);
    }
};
