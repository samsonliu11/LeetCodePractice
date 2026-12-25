// Time: O(2^n * n * k)
// Space: O(2^n)
// Topic: Dynamic Programming, Bitmask, Greedy
class Solution {
public:
    vector<int> concatenatedDivisibility(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        const int n = nums.size(), full = (1 << n) - 1;
        vector<int> shift(n, 1);
        for (int i = 0; i < n; ++i) {
            for (int x = nums[i]; x; x /= 10) shift[i] = shift[i] * 10 % k;
        }
        const auto append = [&](int rest, int i) { return (rest * shift[i] + nums[i]) % k; };
        // good[mask]: remainders of the numbers in mask that some order of the others completes to 0.
        vector<bitset<100>> good(full + 1);
        good[full][0] = true;
        for (int mask = full - 1; mask >= 0; --mask) {
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) continue;
                const auto& after = good[mask | 1 << i];
                for (int rest = 0; after.any() && rest < k; ++rest) {
                    if (after[append(rest, i)]) good[mask][rest] = true;
                }
            }
        }
        if (!good[0][0]) return {};
        vector<int> order;
        for (int mask = 0, rest = 0; mask != full;) {
            int i = 0;
            while (mask >> i & 1 || !good[mask | 1 << i][append(rest, i)]) ++i;
            order.push_back(nums[i]);
            rest = append(rest, i);
            mask |= 1 << i;
        }
        return order;
    }
};
