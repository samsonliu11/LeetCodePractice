// Time: O(n log n)
// Space: O(n)
// Topic: Computational Geometry

class Solution {
public:
    bool isRectangleCover(vector<vector<int>>& rectangles) {
        long long area = 0;
        int minX = INT_MAX, minY = INT_MAX, maxX = INT_MIN, maxY = INT_MIN;
        // Interior corners appear an even number of times; only the 4 outer corners stay odd.
        set<pair<int, int>> corners;
        auto toggle = [&](int x, int y) {
            auto it = corners.find({x, y});
            if (it == corners.end()) {
                corners.insert({x, y});
            } else {
                corners.erase(it);
            }
        };
        for (const auto& r : rectangles) {
            area += 1LL * (r[2] - r[0]) * (r[3] - r[1]);
            minX = min(minX, r[0]);
            minY = min(minY, r[1]);
            maxX = max(maxX, r[2]);
            maxY = max(maxY, r[3]);
            toggle(r[0], r[1]);
            toggle(r[0], r[3]);
            toggle(r[2], r[1]);
            toggle(r[2], r[3]);
        }
        if (area != 1LL * (maxX - minX) * (maxY - minY) || corners.size() != 4) return false;
        return corners.count({minX, minY}) && corners.count({minX, maxY}) &&
               corners.count({maxX, minY}) && corners.count({maxX, maxY});
    }
};
