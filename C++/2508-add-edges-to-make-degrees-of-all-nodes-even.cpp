// Time: O(n + e)
// Space: O(n + e)
// Topic: Graph, Hash Table
class Solution {
public:
    bool isPossible(int n, vector<vector<int>>& edges) {
        vector<unordered_set<int>> adjacent(n + 1);
        for (const auto& edge : edges) {
            adjacent[edge[0]].insert(edge[1]);
            adjacent[edge[1]].insert(edge[0]);
        }
        vector<int> odd;
        for (int v = 1; v <= n; ++v) {
            if (adjacent[v].size() % 2) odd.push_back(v);
        }
        const auto free = [&](int a, int b) { return !adjacent[a].count(b); };
        if (odd.empty()) return true;
        if (odd.size() == 2) {
            const int a = odd[0], b = odd[1];
            if (free(a, b)) return true;
            // Otherwise both need new edges to one common vertex.
            for (int v = 1; v <= n; ++v) {
                if (v != a && v != b && free(a, v) && free(b, v)) return true;
            }
            return false;
        }
        if (odd.size() != 4) return false;
        const int a = odd[0], b = odd[1], c = odd[2], d = odd[3];
        return (free(a, b) && free(c, d)) || (free(a, c) && free(b, d)) || (free(a, d) && free(b, c));
    }
};
