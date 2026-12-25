// Time: O(n a(n)) expected
// Space: O(n)
// Topic: Union Find, Hash Table, Geometry
class Solution {
public:
    int maxActivated(vector<vector<int>>& points) {
        const int n = points.size();
        vector<int> parent(n), size(n, 1);
        iota(parent.begin(), parent.end(), 0);
        const auto find = [&](int x) {
            while (parent[x] != x) x = parent[x] = parent[parent[x]];
            return x;
        };
        for (const int axis : {0, 1}) {
            unordered_map<int, int> first;
            for (int i = 0; i < n; ++i) {
                int a = find(i), b = find(first.emplace(points[i][axis], i).first->second);
                if (a == b) continue;
                if (size[a] < size[b]) swap(a, b);
                parent[b] = a;
                size[a] += size[b];
            }
        }
        // The new point links one component by its column and another by its row.
        int largest = 0, second = 0;
        for (int i = 0; i < n; ++i) {
            if (parent[i] != i) continue;
            second = max(second, min(largest, size[i]));
            largest = max(largest, size[i]);
        }
        return largest + second + 1;
    }
};
