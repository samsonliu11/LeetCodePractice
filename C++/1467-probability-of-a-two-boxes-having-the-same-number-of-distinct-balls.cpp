// Time: O(k^2 * n * b) for k colors, 2n balls and b balls per color
// Space: O(k * n)
// Topic: Dynamic Programming, Combinatorics, Probability
class Solution {
public:
    double getProbability(vector<int>& balls) {
        const int colors = balls.size();
        const int half = accumulate(balls.begin(), balls.end(), 0) / 2;
        const auto choose = [](int n, int r) {
            double ways = 1;
            for (int i = 1; i <= r; ++i) ways = ways * (n - r + i) / i;
            return ways;
        };
        // ways[d][t]: choices of t balls for the first box in which it leads by d - colors kinds.
        // Every count is below C(48, 24) < 2^53 and therefore exact.
        vector<vector<double>> ways(2 * colors + 1, vector<double>(half + 1));
        ways[colors][0] = 1;
        for (int count : balls) {
            vector<vector<double>> next(2 * colors + 1, vector<double>(half + 1));
            for (int lead = 0; lead <= 2 * colors; ++lead) {
                for (int taken = 0; taken <= half; ++taken) {
                    if (ways[lead][taken] == 0) continue;
                    for (int here = 0; here <= count && taken + here <= half; ++here) {
                        const int to = lead + (here == count) - (here == 0);
                        next[to][taken + here] += ways[lead][taken] * choose(count, here);
                    }
                }
            }
            ways.swap(next);
        }
        return ways[colors][half] / choose(2 * half, half);
    }
};
