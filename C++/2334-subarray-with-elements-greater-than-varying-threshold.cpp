// Time: O(n)
// Space: O(n)
// Topic: Monotonic Stack
class Solution {
public:
    int validSubarraySize(vector<int>& nums, int threshold) {
        const int n = nums.size();
        // Indices of nondecreasing values; each popped value is the minimum of its widest window.
        vector<int> rising{-1};
        for (int i = 0; i <= n; ++i) {
            const int current = i < n ? nums[i] : 0;
            while (rising.size() > 1 && nums[rising.back()] > current) {
                const long long lowest = nums[rising.back()];
                rising.pop_back();
                const int size = i - rising.back() - 1;
                if (lowest * size > threshold) return size;
            }
            rising.push_back(i);
        }
        return -1;
    }
};
