// Time: O(n^2) for n bits
// Space: O(n)
// Topic: Combinatorics, Bit Manipulation, Math
class Solution {
public:
    int countKReducibleNumbers(string s, int k) {
        constexpr long long kMod = 1'000'000'007;
        const int n = s.size();
        vector<long long> factorial(n + 1, 1), inverse(n + 1, 1);
        for (int i = 1; i <= n; ++i) {
            factorial[i] = factorial[i - 1] * i % kMod;
            if (i > 1) inverse[i] = (kMod - kMod / i) * inverse[kMod % i] % kMod;
        }
        // From single inverses to inverse factorials.
        for (int i = 1; i <= n; ++i) inverse[i] = inverse[i] * inverse[i - 1] % kMod;
        vector<int> steps(n + 1);
        for (int ones = 2; ones <= n; ++ones) steps[ones] = steps[__builtin_popcount(ones)] + 1;
        long long total = 0;
        for (int i = 0, before = 0; i < n; ++i) {
            if (s[i] == '0') continue;
            // Numbers that agree with n up to here and have a 0 instead: the rest is free.
            const int free = n - 1 - i;
            for (int more = 0; more <= free; ++more) {
                const int ones = before + more;
                if (ones == 0 || steps[ones] >= k) continue;
                total = (total + factorial[free] * inverse[more] % kMod * inverse[free - more]) % kMod;
            }
            ++before;
        }
        return static_cast<int>(total);
    }
};
