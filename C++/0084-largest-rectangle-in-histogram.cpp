// Time: O(n)
// Space: O(n)
// Topic: Monotonic Stack
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        const int n = heights.size();
        // Indices of bars with increasing heights; -1 bounds the left side.
        vector<int> rising{-1};
        int best = 0;
        for (int i = 0; i <= n; ++i) {
            const int height = i < n ? heights[i] : 0;
            // A popped bar extends from its predecessor on the stack to i, both exclusive.
            while (rising.size() > 1 && heights[rising.back()] >= height) {
                const int limiting = heights[rising.back()];
                rising.pop_back();
                best = max(best, limiting * (i - rising.back() - 1));
            }
            rising.push_back(i);
        }
        return best;
    }
};
