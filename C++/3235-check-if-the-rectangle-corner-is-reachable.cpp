// Time: O(n^2)
// Space: O(n)
// Topic: Geometry, Depth-First Search, Graph
class Solution {
public:
    bool canReachCorner(int xCorner, int yCorner, vector<vector<int>>& circles) {
        const long long width = xCorner, height = yCorner;
        // Whether the circle meets the axis-parallel segment from (x1, y1) to (x2, y2).
        const auto meets = [](const vector<int>& c, long long x1, long long y1, long long x2, long long y2) {
            const long long dx = c[0] - clamp<long long>(c[0], x1, x2), dy = c[1] - clamp<long long>(c[1], y1, y2);
            return dx * dx + dy * dy <= static_cast<long long>(c[2]) * c[2];
        };
        const auto linked = [&](const vector<int>& a, const vector<int>& b) {
            const long long dx = a[0] - b[0], dy = a[1] - b[1], reach = static_cast<long long>(a[2]) + b[2];
            if (dx * dx + dy * dy > reach * reach) return false;
            // This point between the centers lies in both circles; it must be inside the rectangle.
            const long long x = static_cast<long long>(a[0]) * b[2] + static_cast<long long>(b[0]) * a[2];
            const long long y = static_cast<long long>(a[1]) * b[2] + static_cast<long long>(b[1]) * a[2];
            return x < width * reach && y < height * reach;
        };
        const int n = circles.size();
        vector<char> seen(n);
        vector<int> todo;
        for (int i = 0; i < n; ++i) {
            const auto& c = circles[i];
            if (meets(c, 0, 0, 0, 0) || meets(c, width, height, width, height)) return false;
            if (meets(c, 0, 0, 0, height) || meets(c, 0, height, width, height)) {
                seen[i] = 1;
                todo.push_back(i);
            }
        }
        // A chain from the left or top side to the right or bottom side blocks every path.
        while (!todo.empty()) {
            const int i = todo.back();
            todo.pop_back();
            const auto& c = circles[i];
            if (meets(c, 0, 0, width, 0) || meets(c, width, 0, width, height)) return false;
            for (int j = 0; j < n; ++j) {
                if (seen[j] || !linked(c, circles[j])) continue;
                seen[j] = 1;
                todo.push_back(j);
            }
        }
        return true;
    }
};
