// Time: O(n)
// Space: O(n)
// Topic: Monotonic Stack, Counting
class Solution {
public:
    long long numberOfSubarrays(vector<int>& nums) {
        // Falling values, each with its occurrences since the last larger one.
        vector<pair<int, int>> stack;
        long long total = 0;
        for (const int x : nums) {
            while (!stack.empty() && stack.back().first < x) stack.pop_back();
            if (stack.empty() || stack.back().first > x) stack.emplace_back(x, 0);
            // Every such occurrence starts one subarray that ends here.
            total += ++stack.back().second;
        }
        return total;
    }
};
