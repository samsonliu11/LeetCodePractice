// Time: O(n^2 log n)
// Space: O(n)
// Topic: Computational Geometry, Line Sweep

class Solution {
public:
    int numPoints(vector<vector<int>>& darts, int r) {
        const int n = darts.size();
        const double eps = 1e-9;
        int best = 1;
        vector<pair<double, int>> events;
        // Fix a dart on the circle boundary and sweep the circle's center angle around it.
        for (int i = 0; i < n; ++i) {
            events.clear();
            for (int j = 0; j < n; ++j) {
                if (i == j) continue;
                const double dx = darts[j][0] - darts[i][0], dy = darts[j][1] - darts[i][1];
                const double d = hypot(dx, dy);
                if (d > 2.0 * r + eps) continue;
                const double mid = atan2(dy, dx);
                // Dart j is covered while the center angle stays within acos(d / 2r) of mid.
                const double half = acos(min(1.0, d / (2.0 * r)));
                events.push_back({mid - half - eps, -1});
                events.push_back({mid + half + eps, 1});
                events.push_back({mid - half - eps + 2 * M_PI, -1});
                events.push_back({mid + half + eps + 2 * M_PI, 1});
            }
            sort(events.begin(), events.end());
            int inside = 1;
            for (const auto& [angle, type] : events) {
                inside -= type;
                best = max(best, inside);
            }
        }
        return min(best, n);
    }
};
