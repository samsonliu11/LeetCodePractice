// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming
class Solution {
public:
    int minSwap(vector<int>& nums1, vector<int>& nums2) {
        const int n = nums1.size();
        // Fewest swaps so far when the current pair is kept or swapped.
        int kept = 0, swapped = 1;
        for (int i = 1; i < n; ++i) {
            int next_kept = n, next_swapped = n;
            if (nums1[i - 1] < nums1[i] && nums2[i - 1] < nums2[i]) {
                next_kept = kept;
                next_swapped = swapped + 1;
            }
            // Here the neighbors must be in opposite states.
            if (nums1[i - 1] < nums2[i] && nums2[i - 1] < nums1[i]) {
                next_kept = min(next_kept, swapped);
                next_swapped = min(next_swapped, kept + 1);
            }
            kept = next_kept;
            swapped = next_swapped;
        }
        return min(kept, swapped);
    }
};
