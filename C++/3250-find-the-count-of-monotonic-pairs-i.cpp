// Time: O(n + v) for values up to v
// Space: O(1)
// Topic: Combinatorics, Math, Prefix Sum
class Solution {
public:
    int countOfPairs(vector<int>& nums) {
        constexpr long long kMod = 1'000'000'007;
        const int n = nums.size();
        // Forced growth of arr1 removed, a non-decreasing sequence from 0 to room is left.
        int room = nums.back();
        for (int i = 1; i < n; ++i) room -= max(nums[i] - nums[i - 1], 0);
        if (room < 0) return 0;
        // C(n + room, room), dividing through modular inverses built on the way.
        vector<long long> inverse(room + 2, 1);
        long long ways = 1;
        for (int i = 1; i <= room; ++i) {
            if (i > 1) inverse[i] = (kMod - kMod / i) * inverse[kMod % i] % kMod;
            ways = ways * (n + i) % kMod * inverse[i] % kMod;
        }
        return static_cast<int>(ways);
    }
};
