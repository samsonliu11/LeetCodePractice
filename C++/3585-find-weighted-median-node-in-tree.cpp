// Time: O((n + q) log n)
// Space: O(n log n)
// Topic: Tree, Binary Lifting, Lowest Common Ancestor
class Solution {
public:
    vector<int> findMedian(int n, vector<vector<int>>& edges, vector<vector<int>>& queries) {
        vector<vector<pair<int, int>>> graph(n);
        for (const auto& edge : edges) {
            graph[edge[0]].emplace_back(edge[1], edge[2]);
            graph[edge[1]].emplace_back(edge[0], edge[2]);
        }
        const int levels = 32 - __builtin_clz(n);
        vector<vector<int>> up(levels, vector<int>(n));
        vector<int> depth(n), order{0};
        vector<long long> length(n);
        for (int i = 0; i < n; ++i) {
            const int v = order[i];
            for (const auto& [child, w] : graph[v]) {
                if (v && child == up[0][v]) continue;
                up[0][child] = v;
                depth[child] = depth[v] + 1;
                length[child] = length[v] + w;
                order.push_back(child);
            }
        }
        for (int k = 1; k < levels; ++k) {
            for (int v = 0; v < n; ++v) up[k][v] = up[k - 1][up[k - 1][v]];
        }
        const auto ancestor = [&](int a, int b) {
            if (depth[a] < depth[b]) swap(a, b);
            for (int k = 0, gap = depth[a] - depth[b]; gap; ++k, gap /= 2) {
                if (gap % 2) a = up[k][a];
            }
            if (a == b) return a;
            for (int k = levels - 1; k >= 0; --k) {
                if (up[k][a] != up[k][b]) a = up[k][a], b = up[k][b];
            }
            return up[0][a];
        };
        vector<int> answer;
        answer.reserve(queries.size());
        for (const auto& query : queries) {
            const int u = query[0], v = query[1], top = ancestor(u, v);
            const long long climb = length[u] - length[top], total = climb + length[v] - length[top];
            int x;
            if (2 * climb >= total) {
                x = u;
                for (int k = levels - 1; k >= 0; --k) {
                    if (2 * (length[u] - length[up[k][x]]) < total) x = up[k][x];
                }
                if (total) x = up[0][x];
            } else {
                // Highest node below top that still covers half of the weight.
                x = v;
                for (int k = levels - 1; k >= 0; --k) {
                    const int y = up[k][x];
                    if (depth[y] > depth[top] && 2 * (climb + length[y] - length[top]) >= total) x = y;
                }
            }
            answer.push_back(x);
        }
        return answer;
    }
};
