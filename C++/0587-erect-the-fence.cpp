// Time: O(n log n)
// Space: O(n)
// Topic: Geometry, Convex Hull, Monotonic Stack
class Solution {
public:
    vector<vector<int>> outerTrees(vector<vector<int>>& trees) {
        vector<vector<int>> points = trees;
        sort(points.begin(), points.end());
        vector<vector<int>> fence;
        // One pass per direction builds the lower and then the upper chain.
        for (int pass = 0; pass < 2; ++pass) {
            const size_t base = fence.size();
            for (const vector<int>& point : points) {
                // Only strict right turns are removed, so collinear trees stay on the fence.
                while (fence.size() >= base + 2 && turn(fence[fence.size() - 2], fence.back(), point) < 0) {
                    fence.pop_back();
                }
                fence.push_back(point);
            }
            reverse(points.begin(), points.end());
        }
        // Chain endpoints repeat, and a fully collinear input repeats everything.
        sort(fence.begin(), fence.end());
        fence.erase(unique(fence.begin(), fence.end()), fence.end());
        return fence;
    }

private:
    static int turn(const vector<int>& a, const vector<int>& b, const vector<int>& c) {
        return (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);
    }
};
