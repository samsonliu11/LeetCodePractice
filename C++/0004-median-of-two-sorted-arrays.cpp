// Time: O(log(min(m, n)))
// Space: O(1)
// Topic: Binary Search
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        const vector<int>& a = nums1.size() <= nums2.size() ? nums1 : nums2;
        const vector<int>& b = nums1.size() <= nums2.size() ? nums2 : nums1;
        const int m = static_cast<int>(a.size());
        const int n = static_cast<int>(b.size());
        const int half = (m + n + 1) / 2;

        // Find the smallest cut of a whose right neighbor is not below b's left neighbor.
        int low = 0, high = m;
        while (low < high) {
            const int cut = low + (high - low) / 2;
            if (a[cut] < b[half - cut - 1]) {
                low = cut + 1;
            } else {
                high = cut;
            }
        }

        const int cutA = low, cutB = half - low;
        const int leftMax = max(cutA > 0 ? a[cutA - 1] : INT_MIN, cutB > 0 ? b[cutB - 1] : INT_MIN);
        if ((m + n) % 2 == 1) return leftMax;
        const int rightMin = min(cutA < m ? a[cutA] : INT_MAX, cutB < n ? b[cutB] : INT_MAX);
        return (static_cast<double>(leftMax) + rightMin) / 2.0;
    }
};
