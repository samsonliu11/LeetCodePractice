// Time: O(z + o + min(z, o) * max(z, o) / l) for z zeros, o ones and limit l
// Space: O(z + o)
// Topic: Combinatorics, Inclusion-Exclusion, Math
class Solution {
public:
    int numberOfStableArrays(int zero, int one, int limit) {
        const int size = max(zero, one);
        vector<long long> factorial(size + 1, 1), inverse(size + 1, 1);
        for (int i = 1; i <= size; ++i) factorial[i] = factorial[i - 1] * i % kMod;
        inverse[size] = power(factorial[size], kMod - 2);
        for (int i = size; i > 0; --i) inverse[i - 1] = inverse[i] * i % kMod;
        const auto choose = [&](int n, int k) {
            return k < 0 || k > n ? 0 : factorial[n] * inverse[k] % kMod * inverse[n - k] % kMod;
        };
        // Ways to split total into runs parts between 1 and limit, by inclusion-exclusion.
        const auto splits = [&](int total, int runs) {
            long long ways = 0;
            for (int over = 0; runs > 0 && over <= runs && total - over * limit >= runs; ++over) {
                const long long term = choose(runs, over) * choose(total - over * limit - 1, runs - 1) % kMod;
                ways += over % 2 ? kMod - term : term;
            }
            return ways % kMod;
        };
        // Runs alternate, so the numbers of runs differ by at most one.
        long long total = 0, before = 0, here = splits(one, 1);
        for (int runs = 1; runs <= zero && runs <= one + 1; ++runs) {
            const long long after = splits(one, runs + 1);
            total = (total + splits(zero, runs) * ((before + 2 * here + after) % kMod)) % kMod;
            before = here;
            here = after;
        }
        return static_cast<int>(total);
    }

private:
    static constexpr long long kMod = 1'000'000'007;

    static long long power(long long base, int exponent) {
        long long result = 1;
        for (; exponent; exponent >>= 1, base = base * base % kMod) {
            if (exponent & 1) result = result * base % kMod;
        }
        return result;
    }
};
