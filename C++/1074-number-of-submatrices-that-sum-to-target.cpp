// Time: O(s^2 * t) expected for shorter side s and longer side t
// Space: O(m * n)
// Topic: Prefix Sum, Hash Table, Matrix
class Solution {
public:
    int numSubmatrixSumTarget(vector<vector<int>>& matrix, int target) {
        const bool wide = matrix.size() <= matrix[0].size();
        const int shorter = wide ? matrix.size() : matrix[0].size();
        const int longer = wide ? matrix[0].size() : matrix.size();
        int matches = 0, round = 0;
        vector<int> strip(longer);
        PrefixCounts prefixes(longer + 1);
        for (int first = 0; first < shorter; ++first) {
            fill(strip.begin(), strip.end(), 0);
            for (int last = first; last < shorter; ++last) {
                ++round;
                ++prefixes.count(0, round);
                int prefix = 0;
                for (int i = 0; i < longer; ++i) {
                    strip[i] += wide ? matrix[last][i] : matrix[i][last];
                    prefix += strip[i];
                    matches += prefixes.count(prefix - target, round);
                    ++prefixes.count(prefix, round);
                }
            }
        }
        return matches;
    }

private:
    // Linear-probing table whose slots expire with their round, so strips share it without clearing.
    class PrefixCounts {
    public:
        explicit PrefixCounts(int prefixes) {
            // Each prefix touches at most two keys, which keeps the table at most half full.
            size_t size = 1;
            while (size < 4 * static_cast<size_t>(prefixes)) size *= 2;
            slots_.resize(size);
        }

        int& count(int key, int round) {
            const size_t mask = slots_.size() - 1;
            const uint32_t mixed = static_cast<uint32_t>(key) * 2654435769u;
            size_t at = (mixed ^ mixed >> 16) & mask;
            while (slots_[at].round == round && slots_[at].key != key) at = (at + 1) & mask;
            if (slots_[at].round != round) slots_[at] = {key, 0, round};
            return slots_[at].count;
        }

    private:
        struct Slot {
            int key = 0, count = 0, round = 0;
        };
        vector<Slot> slots_;
    };
};
