// Time: O(n)
// Space: O(1)
// Topic: Two Pointers, Cycle Detection
class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        // Following i -> nums[i] from 0 enters a cycle exactly at the duplicate.
        int slow = nums[0];
        int fast = nums[nums[0]];
        while (slow != fast) {
            slow = nums[slow];
            fast = nums[nums[fast]];
        }
        slow = 0;
        while (slow != fast) {
            slow = nums[slow];
            fast = nums[fast];
        }
        return slow;
    }
};
