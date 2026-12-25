// Time: O(n)
// Space: O(1)
// Topic: Greedy, Arrays
class Solution {
public:
    long long minimumOperations(vector<int>& nums, vector<int>& target) {
        // An operation raises one step of the difference profile by one and lowers another.
        long long total = 0;
        int last = 0;
        for (size_t i = 0; i < nums.size(); ++i) {
            const int needed = target[i] - nums[i];
            total += max(needed - last, 0);
            last = needed;
        }
        return total + max(-last, 0);
    }
};
