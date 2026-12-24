// Time: O(n)
// Space: O(1)
// Topic: Combinatorics, Dynamic Programming
class Solution {
public:
    int countOrders(int n) {
        constexpr long long kMod = 1000000007;
        long long sequences = 1;
        for (int order = 2; order <= n; ++order) {
            // Among 2 * order slots, any unordered pair hosts the new pickup and its delivery.
            sequences = sequences * order * (2 * order - 1) % kMod;
        }
        return static_cast<int>(sequences);
    }
};
