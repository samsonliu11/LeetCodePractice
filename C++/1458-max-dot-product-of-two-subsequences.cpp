// Time: O(m * n)
// Space: O(n)
// Topic: Dynamic Programming
class Solution {
public:
    int maxDotProduct(vector<int>& nums1, vector<int>& nums2) {
        const int n = nums2.size();
        // best[j]: optimum over nonempty choices from the rows so far and nums2[0..j-1].
        vector<int> best(n + 1, INT_MIN);
        for (int a : nums1) {
            int diagonal = INT_MIN;
            for (int j = 1; j <= n; ++j) {
                // A pair either extends a positive selection or starts a new one.
                const int paired = a * nums2[j - 1] + max(diagonal, 0);
                diagonal = best[j];
                best[j] = max({best[j], best[j - 1], paired});
            }
        }
        return best[n];
    }
};
