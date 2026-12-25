// Time: O(n log v) for values up to v
// Space: O(log v)
// Topic: Greedy, Bit Manipulation, Counting
class Solution {
public:
    int maxSum(vector<int>& nums, int k) {
        int count[30] = {};
        for (const int x : nums) {
            for (int bit = 0; bit < 30; ++bit) count[bit] += x >> bit & 1;
        }
        long long total = 0;
        // The first number collects every bit present, the next every bit left, and so on.
        for (int taken = 0; taken < k; ++taken) {
            long long value = 0;
            for (int bit = 0; bit < 30; ++bit) {
                if (count[bit] > taken) value |= 1LL << bit;
            }
            total = (total + value * value) % 1'000'000'007;
        }
        return static_cast<int>(total);
    }
};
