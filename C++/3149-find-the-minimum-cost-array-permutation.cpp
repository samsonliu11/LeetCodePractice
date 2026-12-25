// Time: O(2^n * n^2)
// Space: O(2^n * n)
// Topic: Dynamic Programming, Bitmask, Traveling Salesman
class Solution {
public:
    vector<int> findPermutation(vector<int>& nums) {
        const int n = nums.size(), full = (1 << n) - 1;
        // rest[mask][last]: cheapest way to append the unused numbers and close the cycle at 0.
        vector<array<int, 14>> rest(full + 1);
        for (auto& row : rest) row.fill(INT_MAX / 2);
        for (int last = 0; last < n; ++last) rest[full][last] = abs(last - nums[0]);
        // Rotations score the same, so the permutation starts with 0.
        for (int mask = full - 2; mask > 0; mask -= 2) {
            for (int last = 0; last < n; ++last) {
                if (!(mask >> last & 1)) continue;
                for (int next = 1; next < n; ++next) {
                    if (mask >> next & 1) continue;
                    rest[mask][last] = min(rest[mask][last], abs(last - nums[next]) + rest[mask | 1 << next][next]);
                }
            }
        }
        vector<int> perm{0};
        for (int mask = 1; mask != full;) {
            const int last = perm.back();
            int next = 1;
            while (mask >> next & 1 || abs(last - nums[next]) + rest[mask | 1 << next][next] != rest[mask][last]) ++next;
            perm.push_back(next);
            mask |= 1 << next;
        }
        return perm;
    }
};
