// Time: O(n log n)
// Space: O(1) beyond sorting
// Topic: Greedy, Sorting
class Solution {
public:
    long long makeSimilar(vector<int>& nums, vector<int>& target) {
        // Parity is fixed, so even and odd numbers are matched apart, each in sorted order.
        const auto order = [](int a, int b) { return a % 2 != b % 2 ? a % 2 < b % 2 : a < b; };
        sort(nums.begin(), nums.end(), order);
        sort(target.begin(), target.end(), order);
        long long raised = 0;
        for (size_t i = 0; i < nums.size(); ++i) raised += max(target[i] - nums[i], 0);
        return raised / 2;
    }
};
