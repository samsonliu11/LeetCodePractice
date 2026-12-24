// Time: O(n log n)
// Space: O(n)
// Topic: Geometry, Sorting
class Solution {
public:
    bool isRectangleCover(vector<vector<int>>& rectangles) {
        int left = INT_MAX, bottom = INT_MAX, right = INT_MIN, top = INT_MIN;
        long long area = 0;
        vector<pair<int, int>> corners;
        corners.reserve(4 * rectangles.size() + 4);
        const auto addCorners = [&](int x1, int y1, int x2, int y2) {
            corners.insert(corners.end(), {{x1, y1}, {x1, y2}, {x2, y1}, {x2, y2}});
        };
        for (const vector<int>& r : rectangles) {
            left = min(left, r[0]);
            bottom = min(bottom, r[1]);
            right = max(right, r[2]);
            top = max(top, r[3]);
            area += static_cast<long long>(r[2] - r[0]) * (r[3] - r[1]);
            addCorners(r[0], r[1], r[2], r[3]);
        }
        if (area != static_cast<long long>(right - left) * (top - bottom)) return false;

        // Corner parity fixes coverage parity: if all corners pair up with those of the bounding box,
        // every inner point is covered an odd number of times, and equal area makes that exactly once.
        addCorners(left, bottom, right, top);
        sort(corners.begin(), corners.end());
        for (size_t i = 0; i < corners.size(); i += 2) {
            if (corners[i] != corners[i + 1]) return false;
        }
        return true;
    }
};
