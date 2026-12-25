// Time: O(n + b 2^b) for b = 20 bits
// Space: O(2^b)
// Topic: Bit Manipulation, Dynamic Programming, Inclusion-Exclusion
class Solution {
public:
    int countEffective(vector<int>& nums) {
        constexpr long long kMod = 1'000'000'007;
        constexpr int kSize = 1 << 20;
        const int n = nums.size();
        // inside[mask]: numbers whose bits all lie in mask.
        vector<int> inside(kSize), power(n + 1, 1);
        int full = 0;
        for (const int x : nums) {
            ++inside[x];
            full |= x;
        }
        for (int bit = 1; bit < kSize; bit <<= 1) {
            for (int mask = 0; mask < kSize; ++mask) {
                if (mask & bit) inside[mask] += inside[mask ^ bit];
            }
        }
        for (int i = 1; i <= n; ++i) power[i] = 2 * power[i - 1] % kMod;
        // Kept sets that miss some bit of the full OR, by inclusion-exclusion over the missed bits.
        long long total = 0;
        for (int missed = full; missed; missed = (missed - 1) & full) {
            const int kept = power[inside[full ^ missed]];
            total += __builtin_parity(missed) ? kept : -kept;
        }
        return static_cast<int>((total % kMod + kMod) % kMod);
    }
};
