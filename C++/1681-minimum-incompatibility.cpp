// Time: O(3^n) worst case
// Space: O(2^n)
// Topic: Dynamic Programming, Bitmask
class Solution {
public:
    int minimumIncompatibility(vector<int>& nums, int k) {
        const int n = nums.size(), size = n / k, full = (1 << n) - 1;
        constexpr int unreachable = INT_MAX / 2;
        // spread[group]: incompatibility of a legal group of the right size, otherwise -1.
        vector<int> spread(full + 1, -1);
        for (int group = 1; group <= full; ++group) {
            if (__builtin_popcount(group) != size) continue;
            int seen = 0;
            for (int i = 0; i < n; ++i) seen |= group >> i & 1 ? 1 << nums[i] : 0;
            if (__builtin_popcount(seen) == size) {
                spread[group] = 31 - __builtin_clz(seen) - __builtin_ctz(seen);
            }
        }
        vector<int> cost(full + 1, unreachable);
        cost[0] = 0;
        for (int used = 0; used < full; ++used) {
            if (cost[used] == unreachable) continue;
            // The first unused element belongs to the next group, which fixes the group order.
            const int rest = full ^ used, first = rest & -rest, others = rest ^ first;
            for (int part = others;; part = (part - 1) & others) {
                const int group = part | first;
                if (spread[group] >= 0) {
                    cost[used | group] = min(cost[used | group], cost[used] + spread[group]);
                }
                if (part == 0) break;
            }
        }
        return cost[full] == unreachable ? -1 : cost[full];
    }
};
