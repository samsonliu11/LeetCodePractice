// Time: O(n^2 log n)
// Space: O(n^2)
// Topic: Union-Find, Greedy, Sorting, Geometry
class Solution {
public:
    int maxPartitionFactor(vector<vector<int>>& points) {
        const int n = points.size();
        vector<tuple<int, int, int>> pairs;
        pairs.reserve(n * (n - 1) / 2);
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                pairs.emplace_back(abs(points[i][0] - points[j][0]) + abs(points[i][1] - points[j][1]), i, j);
            }
        }
        sort(pairs.begin(), pairs.end());
        // Nodes 0..n-1 stand for "in group A" and n..2n-1 for "in group B".
        vector<int> parent(2 * n);
        iota(parent.begin(), parent.end(), 0);
        const auto find = [&](int x) {
            while (parent[x] != x) x = parent[x] = parent[parent[x]];
            return x;
        };
        for (const auto& [distance, i, j] : pairs) {
            // The closest pair that can no longer be separated bounds the factor.
            if (find(i) == find(j)) return distance;
            parent[find(i)] = find(j + n);
            parent[find(i + n)] = find(j);
        }
        return 0;
    }
};
