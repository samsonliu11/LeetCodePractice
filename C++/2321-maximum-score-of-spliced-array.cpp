// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming, Kadane, Arrays
class Solution {
public:
    int maximumsSplicedArray(vector<int>& nums1, vector<int>& nums2) {
        // Sum of a plus the best segment of gains b - a, possibly empty.
        const auto improve = [](const vector<int>& a, const vector<int>& b) {
            int sum = 0, ending = 0, gain = 0;
            for (size_t i = 0; i < a.size(); ++i) {
                sum += a[i];
                ending = max(ending + b[i] - a[i], 0);
                gain = max(gain, ending);
            }
            return sum + gain;
        };
        return max(improve(nums1, nums2), improve(nums2, nums1));
    }
};
