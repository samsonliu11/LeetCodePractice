// Time: O(n^2)
// Space: O(n)
// Topic: Computational Geometry

class Solution {
public:
    int maxPoints(vector<vector<int>>& points) {
        const int n = points.size();
        int best = 1;
        unordered_map<long long, int> slopes;
        for (int i = 0; i < n; ++i) {
            slopes.clear();
            for (int j = i + 1; j < n; ++j) {
                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];
                const int g = gcd(dx, dy);
                dx /= g;
                dy /= g;
                // Canonical direction so that opposite vectors share one key.
                if (dx < 0 || (dx == 0 && dy < 0)) {
                    dx = -dx;
                    dy = -dy;
                }
                const long long key = static_cast<long long>(dx) * 100000 + (dy + 50000);
                best = max(best, ++slopes[key] + 1);
            }
        }
        return best;
    }
};
