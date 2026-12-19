// Time: O((n + q * H) log n), H = 100
// Space: O(n)
// Topic: Binary Search, Sorting

class Solution {
public:
    vector<int> countRectangles(vector<vector<int>>& rectangles, vector<vector<int>>& points) {
        // Heights are tiny, so bucket lengths by height and binary search each taller bucket.
        vector<vector<int>> byHeight(101);
        for (const auto& r : rectangles) byHeight[r[1]].push_back(r[0]);
        for (auto& lengths : byHeight) sort(lengths.begin(), lengths.end());
        vector<int> result;
        result.reserve(points.size());
        for (const auto& p : points) {
            int count = 0;
            for (int h = p[1]; h <= 100; ++h) {
                const auto& lengths = byHeight[h];
                count += lengths.end() - lower_bound(lengths.begin(), lengths.end(), p[0]);
            }
            result.push_back(count);
        }
        return result;
    }
};
