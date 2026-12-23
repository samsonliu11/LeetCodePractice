// Time: O(n^2 * S / w) for S = n * max(nums) / 2 and word size w
// Space: O(n * S / w)
// Topic: Dynamic Programming, Bitset
class Solution {
public:
    bool splitArraySameAverage(vector<int>& nums) {
        const int n = static_cast<int>(nums.size());
        const int half = n / 2;
        const int total = accumulate(nums.begin(), nums.end(), 0);
        // One side has at most half the elements, so its sum is at most 15 * 10^4.
        vector<bitset<150001>> sums(half + 1);
        sums[0][0] = true;
        for (int num : nums) {
            for (int size = half; size > 0; --size) sums[size] |= sums[size - 1] << num;
        }
        for (int size = 1; size <= half; ++size) {
            if (total * size % n == 0 && sums[size][total * size / n]) return true;
        }
        return false;
    }
};
