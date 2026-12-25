// Time: O(d * m / w) for d distinct values up to m and word size w
// Space: O(m / w)
// Topic: Dynamic Programming, Bitset, Sorting
class Solution {
public:
    int maxTotalReward(vector<int>& rewardValues) {
        sort(rewardValues.begin(), rewardValues.end());
        rewardValues.erase(unique(rewardValues.begin(), rewardValues.end()), rewardValues.end());
        const int top = rewardValues.back();
        // Bit x of totals: a total of x can be collected.
        vector<uint64_t> totals(2 * top / 64 + 2);
        totals[0] = 1;
        for (const int value : rewardValues) {
            const int words = value / 64, bits = value % 64;
            // Only totals below value may grow; they are copied value places higher.
            uint64_t last = totals[words] & ((uint64_t{1} << bits) - 1);
            for (int i = words; i >= 0; --i) {
                const uint64_t part = i == words ? last : totals[i];
                if (bits) totals[i + words + 1] |= part >> (64 - bits);
                totals[i + words] |= part << bits;
            }
        }
        int best = 2 * top;
        while (!(totals[best / 64] >> best % 64 & 1)) --best;
        return best;
    }
};
