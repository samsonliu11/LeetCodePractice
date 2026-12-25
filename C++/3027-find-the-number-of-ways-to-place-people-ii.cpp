// Time: O(n^2)
// Space: O(1) beyond sorting
// Topic: Sorting, Geometry, Enumeration
class Solution {
public:
    int numberOfPairs(vector<vector<int>>& points) {
        sort(points.begin(), points.end(), [](const auto& a, const auto& b) {
            return a[0] != b[0] ? a[0] < b[0] : a[1] > b[1];
        });
        int pairs = 0;
        for (size_t i = 0; i < points.size(); ++i) {
            const int top = points[i][1];
            // Any point at or below the best one so far has that one inside its fence.
            long long highest = LLONG_MIN;
            for (size_t j = i + 1; j < points.size(); ++j) {
                const int y = points[j][1];
                if (y > top || y <= highest) continue;
                ++pairs;
                highest = y;
            }
        }
        return pairs;
    }
};
