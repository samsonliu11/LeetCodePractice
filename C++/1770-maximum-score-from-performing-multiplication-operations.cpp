// Time: O(m^2)
// Space: O(m)
// Topic: Dynamic Programming, Arrays
class Solution {
public:
    int maximumScore(vector<int>& nums, vector<int>& multipliers) {
        const int n = nums.size(), m = multipliers.size();
        // best[left]: score of the operations from op on, with left numbers gone from the front.
        vector<int> best(m + 1);
        for (int op = m - 1; op >= 0; --op) {
            for (int left = 0; left <= op; ++left) {
                const int front = multipliers[op] * nums[left] + best[left + 1];
                const int back = multipliers[op] * nums[n - 1 - (op - left)] + best[left];
                best[left] = max(front, back);
            }
        }
        return best[0];
    }
};
