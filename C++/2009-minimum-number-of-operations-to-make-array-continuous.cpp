// Time: O(n log n)
// Space: O(1) beyond sorting
// Topic: Sorting, Sliding Window, Greedy
class Solution {
public:
    int minOperations(vector<int>& nums) {
        const int n = nums.size();
        sort(nums.begin(), nums.end());
        nums.erase(unique(nums.begin(), nums.end()), nums.end());
        // Distinct values within a window of n consecutive numbers can stay.
        int kept = 0;
        for (size_t start = 0, end = 0; end < nums.size(); ++end) {
            while (nums[end] - nums[start] >= n) ++start;
            kept = max(kept, static_cast<int>(end - start + 1));
        }
        return n - kept;
    }
};
