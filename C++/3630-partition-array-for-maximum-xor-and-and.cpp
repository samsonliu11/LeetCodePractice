// Time: O(2^n * n * r) for rank r at most n
// Space: O(2^n)
// Topic: Bit Manipulation, Linear Basis, Enumeration
class Solution {
public:
    long long maximizeXorAndXor(vector<int>& nums) {
        const int n = nums.size(), full = (1 << n) - 1;
        // XOR, OR and AND of every subset; the empty AND stays all ones here.
        vector<int> xors(1 << n), ors(1 << n), ands(1 << n, -1);
        for (int mask = 1; mask <= full; ++mask) {
            const int x = nums[__builtin_ctz(mask)], rest = mask & (mask - 1);
            xors[mask] = xors[rest] ^ x;
            ors[mask] = ors[rest] | x;
            ands[mask] = ands[rest] & x;
        }
        long long best = 0;
        for (int group = 0; group <= full; ++group) {
            const int others = full ^ group, common = xors[others];
            const long long base = (group ? ands[group] : 0) + static_cast<long long>(common);
            if (base + 2LL * (ors[others] & ~common) <= best) continue;
            // Splitting the others keeps their common XOR and doubles what one side has outside it.
            int basis[30], rank = 0, outside = 0;
            for (int left = others; left; left &= left - 1) {
                int x = nums[__builtin_ctz(left)] & ~common;
                for (int i = 0; i < rank; ++i) x = min(x, x ^ basis[i]);
                if (x) basis[rank++] = x;
            }
            sort(basis, basis + rank, greater<>());
            for (int i = 0; i < rank; ++i) outside = max(outside, outside ^ basis[i]);
            best = max(best, base + 2LL * outside);
        }
        return best;
    }
};
