// Time: O(n)
// Space: O(1)
// Topic: Greedy, Bit Manipulation, Tree
class Solution {
public:
    long long maximumValueSum(vector<int>& nums, int k, vector<vector<int>>&) {
        // Operations along a path flip only its ends: any even number of nodes can be flipped.
        long long total = 0;
        int flips = 0, smallest = INT_MAX;
        for (const int value : nums) {
            const int gain = (value ^ k) - value;
            total += value + max(gain, 0);
            flips += gain > 0;
            smallest = min(smallest, abs(gain));
        }
        return flips % 2 ? total - smallest : total;
    }
};
