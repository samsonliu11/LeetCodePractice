// Time: O((n + q) * (log n + w)) for w = 26 weights
// Space: O(n * (log n + w))
// Topic: Tree, Binary Lifting, Counting
class Solution {
public:
    vector<int> minOperationsQueries(int n, vector<vector<int>>& edges,
                                     vector<vector<int>>& queries) {
        constexpr int weights = 26;
        vector<vector<pair<int, int>>> tree(n);
        for (const auto& edge : edges) {
            tree[edge[0]].push_back({edge[1], edge[2] - 1});
            tree[edge[1]].push_back({edge[0], edge[2] - 1});
        }
        int levels = 1;
        while (1 << levels < n) ++levels;
        // up[k][v]: ancestor 2^k above v; count[v][w]: edges of weight w between the root and v.
        vector<vector<int>> up(levels, vector<int>(n));
        vector<array<int, weights>> count(n);
        vector<int> depth(n), order{0};
        for (int i = 0; i < n; ++i) {
            const int node = order[i];
            for (int k = 1; k < levels; ++k) up[k][node] = up[k - 1][up[k - 1][node]];
            for (const auto& [child, weight] : tree[node]) {
                if (child == up[0][node]) continue;
                up[0][child] = node;
                depth[child] = depth[node] + 1;
                count[child] = count[node];
                ++count[child][weight];
                order.push_back(child);
            }
        }

        const auto meet = [&](int a, int b) {
            if (depth[a] < depth[b]) swap(a, b);
            for (int k = 0; k < levels; ++k) {
                if ((depth[a] - depth[b]) >> k & 1) a = up[k][a];
            }
            if (a == b) return a;
            for (int k = levels - 1; k >= 0; --k) {
                if (up[k][a] != up[k][b]) {
                    a = up[k][a];
                    b = up[k][b];
                }
            }
            return up[0][a];
        };
        vector<int> answer;
        answer.reserve(queries.size());
        for (const auto& query : queries) {
            const int a = query[0], b = query[1], top = meet(a, b);
            // Every edge changes except those that already have the most common weight.
            int common = 0;
            for (int w = 0; w < weights; ++w) {
                common = max(common, count[a][w] + count[b][w] - 2 * count[top][w]);
            }
            answer.push_back(depth[a] + depth[b] - 2 * depth[top] - common);
        }
        return answer;
    }
};
