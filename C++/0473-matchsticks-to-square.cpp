// Time: O(n * 2^n)
// Space: O(2^n)
// Topic: Bitmask DP

class Solution {
public:
    bool makesquare(vector<int>& matchsticks) {
        const int n = matchsticks.size();
        long long total = 0;
        for (int x : matchsticks) total += x;
        if (total % 4) return false;
        const long long side = total / 4;
        // fill[mask] is the length on the side being built after using mask, or -1 if unreachable.
        vector<long long> fill(1 << n, -1);
        fill[0] = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (fill[mask] < 0) continue;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) continue;
                const long long next = fill[mask] + matchsticks[i];
                if (next <= side) fill[mask | 1 << i] = next % side;
            }
        }
        return fill[(1 << n) - 1] == 0;
    }
};
