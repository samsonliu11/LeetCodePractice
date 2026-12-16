// Time: O(n^2 * S / w)
// Space: O(n * S / w)
// Topic: Dynamic Programming, Bit Manipulation

class Solution {
public:
    bool splitArraySameAverage(vector<int>& nums) {
        constexpr int kMaxSum = 150000;
        const int n = nums.size();
        const int total = accumulate(nums.begin(), nums.end(), 0);
        const int half = n / 2;
        // reach[s] has bit t set when some s elements sum to t; the smaller side has <= n/2 items.
        vector<bitset<kMaxSum + 1>> reach(half + 1);
        reach[0][0] = 1;
        for (int x : nums) {
            for (int s = half; s >= 1; --s) reach[s] |= reach[s - 1] << x;
        }
        for (int s = 1; s <= half; ++s) {
            if (1LL * total * s % n == 0 && reach[s][1LL * total * s / n]) return true;
        }
        return false;
    }
};
