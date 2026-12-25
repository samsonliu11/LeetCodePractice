// Time: O(n + m)
// Space: O(1)
// Topic: Two Pointers, Greedy, Dynamic Programming
class Solution {
public:
    int maxSum(vector<int>& nums1, vector<int>& nums2) {
        const size_t n = nums1.size(), m = nums2.size();
        long long first = 0, second = 0;
        for (size_t i = 0, j = 0; i < n || j < m;) {
            if (j == m || (i < n && nums1[i] < nums2[j])) {
                first += nums1[i++];
            } else if (i == n || nums2[j] < nums1[i]) {
                second += nums2[j++];
            } else {
                // A common value lets both paths continue from the better sum.
                first = second = max(first, second) + nums1[i];
                ++i;
                ++j;
            }
        }
        return static_cast<int>(max(first, second) % 1'000'000'007);
    }
};
