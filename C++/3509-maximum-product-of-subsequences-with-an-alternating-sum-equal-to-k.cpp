// Time: O(n * p * s / w) for p distinct products up to limit, sum range s and word size w
// Space: O(p * s / w)
// Topic: Dynamic Programming, Bitset, Hash Table
class Solution {
public:
    int maxProduct(vector<int>& nums, int k, int limit) {
        constexpr int kOffset = 900;
        using Sums = bitset<2 * kOffset + 1>;
        if (abs(k) > kOffset) return -1;
        // sums[product][parity of the length]: reachable alternating sums; limit + 1 means too large.
        map<int, array<Sums, 2>> sums;
        for (const int x : nums) {
            auto next = sums;
            for (const auto& [product, byParity] : sums) {
                auto& target = next[min(product * x, limit + 1)];
                target[1] |= byParity[0] << x;
                target[0] |= byParity[1] >> x;
            }
            next[min(x, limit + 1)][1].set(kOffset + x);
            sums.swap(next);
        }
        for (auto it = sums.rbegin(); it != sums.rend(); ++it) {
            const auto& [product, byParity] = *it;
            if (product <= limit && (byParity[0] | byParity[1])[kOffset + k]) return product;
        }
        return -1;
    }
};
