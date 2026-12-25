// Time: O(n^2)
// Space: O(1)
// Topic: Dynamic Programming, Matrix
class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& grid) {
        // Only the best path end of the previous row, its column and the runner-up matter.
        int best = 0, second = 0, column = -1;
        for (const auto& row : grid) {
            int next_best = INT_MAX, next_second = INT_MAX, next_column = -1;
            for (int c = 0; c < static_cast<int>(row.size()); ++c) {
                const int sum = row[c] + (c == column ? second : best);
                if (sum < next_best) {
                    next_second = next_best;
                    next_best = sum;
                    next_column = c;
                } else {
                    next_second = min(next_second, sum);
                }
            }
            best = next_best;
            second = next_second;
            column = next_column;
        }
        return best;
    }
};
