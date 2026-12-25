// Time: O(v log v) for largest value v
// Space: O(v)
// Topic: Math, Number Theory, Enumeration
class Solution {
public:
    int countDifferentSubsequenceGCDs(vector<int>& nums) {
        const int highest = *max_element(nums.begin(), nums.end());
        vector<char> present(highest + 1);
        for (int num : nums) present[num] = 1;
        int count = 0;
        for (int divisor = 1; divisor <= highest; ++divisor) {
            // Taking every multiple of the divisor gives the smallest gcd it can achieve.
            int common = 0;
            for (int num = divisor; num <= highest && common != divisor; num += divisor) {
                if (present[num]) common = gcd(common, num);
            }
            count += common == divisor;
        }
        return count;
    }
};
