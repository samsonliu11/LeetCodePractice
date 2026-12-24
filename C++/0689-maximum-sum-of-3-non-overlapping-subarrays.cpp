// Time: O(n)
// Space: O(1)
// Topic: Sliding Window, Dynamic Programming
class Solution {
public:
    vector<int> maxSumOfThreeSubarrays(vector<int>& nums, int k) {
        // Sums stay below 2^31 because nums.length * max(nums) < 2 * 10^4 * 2^16.
        int first = 0, second = 0, third = 0;
        int bestOne = 0, bestTwo = 0, bestThree = 0;
        int one = 0;
        array<int, 2> two{};
        vector<int> three(3);
        for (int end = 0; end < static_cast<int>(nums.size()); ++end) {
            if (end < 2 * k) continue;
            first += nums[end - 2 * k];
            second += nums[end - k];
            third += nums[end];
            if (end < 3 * k - 1) continue;
            // Strict comparisons keep the earliest, hence lexicographically smallest, choice.
            const int start = end - 3 * k + 1;
            if (first > bestOne) {
                bestOne = first;
                one = start;
            }
            if (bestOne + second > bestTwo) {
                bestTwo = bestOne + second;
                two = {one, start + k};
            }
            if (bestTwo + third > bestThree) {
                bestThree = bestTwo + third;
                three = {two[0], two[1], start + 2 * k};
            }
            first -= nums[start];
            second -= nums[start + k];
            third -= nums[start + 2 * k];
        }
        return three;
    }
};
