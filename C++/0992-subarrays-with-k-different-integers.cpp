// Time: O(n)
// Space: O(n)
// Topic: Sliding Window, Two Pointers
class Solution {
public:
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        vector<int> copies(nums.size() + 1);
        int distinct = 0, left = 0, spare = 0, total = 0;
        for (int num : nums) {
            if (copies[num]++ == 0 && ++distinct > k) {
                // The number at left occurs once here, so dropping it removes one kind.
                --copies[nums[left++]];
                --distinct;
                spare = 0;
            }
            // spare counts the removable duplicates before the shortest window with k kinds.
            while (copies[nums[left]] > 1) {
                --copies[nums[left++]];
                ++spare;
            }
            if (distinct == k) total += spare + 1;
        }
        return total;
    }
};
