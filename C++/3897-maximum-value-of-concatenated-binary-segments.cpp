// Time: O(n log n + s) for s bits in total
// Space: O(n)
// Topic: Greedy, Sorting, String
class Solution {
public:
    int maxValue(vector<int>& nums1, vector<int>& nums0) {
        const int n = nums1.size();
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        // Pure ones lead; otherwise the longer block of ones wins, then the shorter gap behind it.
        sort(order.begin(), order.end(), [&](int a, int b) {
            const bool pureA = nums0[a] == 0, pureB = nums0[b] == 0;
            if (pureA != pureB) return pureA;
            return nums1[a] != nums1[b] ? nums1[a] > nums1[b] : nums0[a] < nums0[b];
        });
        long long value = 0;
        for (const int i : order) {
            for (int bit = 0; bit < nums1[i]; ++bit) value = (2 * value + 1) % 1'000'000'007;
            for (int bit = 0; bit < nums0[i]; ++bit) value = 2 * value % 1'000'000'007;
        }
        return static_cast<int>(value);
    }
};
