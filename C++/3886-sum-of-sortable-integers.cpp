// Time: O(n log log n), the sum of n / k over divisors k
// Space: O(n)
// Topic: Number Theory, Sorting, Arrays
class Solution {
public:
    int sortableIntegers(vector<int>& nums) {
        const int n = nums.size();
        // drop[i]: first j >= i with nums[j] > nums[j + 1], or n.
        vector<int> drop(n + 1, n);
        for (int i = n - 2; i >= 0; --i) drop[i] = nums[i] > nums[i + 1] ? i : drop[i + 1];
        const auto sortable = [&](int k) {
            for (int start = 0, highest = 0; start < n; start += k) {
                const int last = start + k - 1, at = drop[start];
                int low = nums[start], high = nums[last];
                if (at < last) {
                    // One descent is allowed if the block is sorted when read around.
                    if (drop[at + 1] < last || nums[last] > nums[start]) return false;
                    low = nums[at + 1];
                    high = nums[at];
                }
                if (low < highest) return false;
                highest = high;
            }
            return true;
        };
        int total = 0;
        for (int k = 1; k <= n; ++k) {
            if (n % k == 0 && sortable(k)) total += k;
        }
        return total;
    }
};
