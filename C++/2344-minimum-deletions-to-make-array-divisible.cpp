// Time: O(n log n + m + log v) for values up to v
// Space: O(1) beyond sorting
// Topic: Number Theory, Sorting, Greedy
class Solution {
public:
    int minOperations(vector<int>& nums, vector<int>& numsDivide) {
        int common = 0;
        for (const int x : numsDivide) common = gcd(common, x);
        // The least divisor of the common gcd stays; everything below it goes.
        int least = INT_MAX;
        for (const int x : nums) {
            if (common % x == 0) least = min(least, x);
        }
        if (least == INT_MAX) return -1;
        return count_if(nums.begin(), nums.end(), [&](int x) { return x < least; });
    }
};
