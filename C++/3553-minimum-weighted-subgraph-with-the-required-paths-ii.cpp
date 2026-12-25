// Time: O(n log n + q)
// Space: O(n log n)
// Topic: Tree, Lowest Common Ancestor, Sparse Table
class Solution {
public:
    vector<int> minimumWeight(vector<vector<int>>& edges, vector<vector<int>>& queries) {
        const int n = edges.size() + 1;
        vector<vector<pair<int, int>>> graph(n);
        for (const auto& edge : edges) {
            graph[edge[0]].emplace_back(edge[1], edge[2]);
            graph[edge[1]].emplace_back(edge[0], edge[2]);
        }
        // parents[0][i]: preorder position of the parent of the i-th visited node.
        vector<int> place(n, -1), depth(n), stack{0}, above(n);
        vector<vector<int>> parents(1);
        while (!stack.empty()) {
            const int v = stack.back();
            stack.pop_back();
            place[v] = parents[0].size();
            parents[0].push_back(above[v]);
            for (const auto& [child, w] : graph[v]) {
                if (place[child] >= 0) continue;
                above[child] = place[v];
                depth[child] = depth[v] + w;
                stack.push_back(child);
            }
        }
        for (int span = 1; 2 * span <= n; span *= 2) {
            const auto& half = parents.back();
            vector<int> full(n - 2 * span + 1);
            for (size_t i = 0; i < full.size(); ++i) full[i] = min(half[i], half[i + span]);
            parents.push_back(std::move(full));
        }
        vector<int> deep(n);
        for (int v = 0; v < n; ++v) deep[place[v]] = depth[v];
        const auto distance = [&](int a, int b) {
            const auto [low, high] = minmax({place[a], place[b]});
            if (low == high) return 0;
            // The LCA is the smallest parent position among the nodes visited in (low, high].
            const int level = 31 - __builtin_clz(high - low);
            const int top = min(parents[level][low + 1], parents[level][high - (1 << level) + 1]);
            return depth[a] + depth[b] - 2 * deep[top];
        };
        vector<int> answer;
        answer.reserve(queries.size());
        for (const auto& q : queries) {
            answer.push_back((distance(q[0], q[1]) + distance(q[1], q[2]) + distance(q[0], q[2])) / 2);
        }
        return answer;
    }
};
