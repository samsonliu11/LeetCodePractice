// Time: O(log n) on average, O(n) if most values are equal
// Space: O(1)
// Topic: Binary Search, Arrays
class Solution {
public:
    int findMin(vector<int>& nums) {
        int low = 0, high = static_cast<int>(nums.size()) - 1;
        while (low < high) {
            const int middle = low + (high - low) / 2;
            if (nums[middle] > nums[high]) low = middle + 1;
            else if (nums[middle] < nums[high]) high = middle;
            // Equal values hide the side, but the end has a copy left of it.
            else --high;
        }
        return nums[low];
    }
};
