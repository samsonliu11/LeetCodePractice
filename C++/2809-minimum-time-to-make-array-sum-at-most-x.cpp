// Time: O(n^2)
// Space: O(n)
// Topic: Dynamic Programming, Greedy, Sorting
class Solution {
public:
    int minimumTime(vector<int>& nums1, vector<int>& nums2, int x) {
        const int n = nums1.size();
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        // Among the reset indices, faster growth should be reset later.
        sort(order.begin(), order.end(), [&](int a, int b) { return nums2[a] < nums2[b]; });

        // saved[j]: largest total removed by j resets, the last of them at second j.
        vector<int> saved(n + 1);
        for (int i = 0; i < n; ++i) {
            const int start = nums1[order[i]], growth = nums2[order[i]];
            for (int j = i + 1; j > 0; --j) {
                saved[j] = max(saved[j], saved[j - 1] + start + growth * j);
            }
        }
        const int base = accumulate(nums1.begin(), nums1.end(), 0);
        const int rate = accumulate(nums2.begin(), nums2.end(), 0);
        // Resetting an index twice wastes the first reset, so n seconds always suffice if any do.
        for (int seconds = 0; seconds <= n; ++seconds) {
            if (base + rate * seconds - saved[seconds] <= x) return seconds;
        }
        return -1;
    }
};
