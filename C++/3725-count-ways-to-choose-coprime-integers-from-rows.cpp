// Time: O(m * v log v) for values up to v
// Space: O(v)
// Topic: Number Theory, Mobius Function, Combinatorics
class Solution {
public:
    int countCoprime(vector<vector<int>>& mat) {
        constexpr long long kMod = 1'000'000'007;
        constexpr int kTop = 150;
        // exact[d]: choices whose greatest common divisor is d.
        vector<long long> exact(kTop + 1, 1);
        for (const auto& row : mat) {
            vector<int> count(kTop + 1);
            for (const int x : row) ++count[x];
            for (int d = 1; d <= kTop; ++d) {
                for (int multiple = 2 * d; multiple <= kTop; multiple += d) count[d] += count[multiple];
                exact[d] = exact[d] * count[d] % kMod;
            }
        }
        for (int d = kTop; d > 0; --d) {
            for (int multiple = 2 * d; multiple <= kTop; multiple += d) exact[d] += kMod - exact[multiple];
            exact[d] %= kMod;
        }
        return static_cast<int>(exact[1]);
    }
};
