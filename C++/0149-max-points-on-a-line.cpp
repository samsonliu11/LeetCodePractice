// Time: O(n^2 log C) expected for coordinate range C
// Space: O(n)
// Topic: Geometry, Hash Table
class Solution {
public:
    int maxPoints(vector<vector<int>>& points) {
        const int n = points.size();
        int best = min(n, 2);
        unordered_map<long long, int> directions;
        for (int i = 0; i < n; ++i) {
            // Lines are counted from their first point, so only later points matter.
            directions.clear();
            for (int j = i + 1; j < n; ++j) {
                int dx = points[j][0] - points[i][0], dy = points[j][1] - points[i][1];
                const int divisor = gcd(dx, dy) * (dx < 0 || (dx == 0 && dy < 0) ? -1 : 1);
                dx /= divisor;
                dy /= divisor;
                // |dy| stays below 2^20, so the packed key is unique per direction.
                best = max(best, 1 + ++directions[dx * (1LL << 21) + dy]);
            }
        }
        return best;
    }
};
