// Time: O(rows * cols)
// Space: O(cols)
// Topic: Monotonic Stack, Matrix
class Solution {
public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        const int cols = matrix[0].size();
        // height[c] counts consecutive ones ending at the current row; the last entry is a sentinel.
        vector<int> height(cols + 1), rising;
        int best = 0;
        for (const vector<char>& row : matrix) {
            rising.assign(1, -1);
            for (int c = 0; c <= cols; ++c) {
                if (c < cols) height[c] = row[c] == '1' ? height[c] + 1 : 0;
                while (rising.size() > 1 && height[rising.back()] >= height[c]) {
                    const int limiting = height[rising.back()];
                    rising.pop_back();
                    best = max(best, limiting * (c - rising.back() - 1));
                }
                rising.push_back(c);
            }
        }
        return best;
    }
};
