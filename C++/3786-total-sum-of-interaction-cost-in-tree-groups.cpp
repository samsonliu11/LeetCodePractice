// Time: O(n * g) for g groups
// Space: O(n + g)
// Topic: Tree, Counting, Depth-First Search
class Solution {
public:
    long long interactionCosts(int n, vector<vector<int>>& edges, vector<int>& group) {
        vector<vector<int>> graph(n);
        for (const auto& edge : edges) {
            graph[edge[0]].push_back(edge[1]);
            graph[edge[1]].push_back(edge[0]);
        }
        vector<int> order{0}, parent(n, -1);
        for (int i = 0; i < n; ++i) {
            for (const int child : graph[order[i]]) {
                if (child == parent[order[i]]) continue;
                parent[child] = order[i];
                order.push_back(child);
            }
        }
        long long cost = 0;
        vector<int> inside(n);
        for (int label = 1; label <= 20; ++label) {
            const long long members = count(group.begin(), group.end(), label);
            if (members < 2) continue;
            for (int v = 0; v < n; ++v) inside[v] = group[v] == label;
            // The edge above v is used by every pair with exactly one member below it.
            for (int i = n - 1; i > 0; --i) {
                const int v = order[i];
                cost += inside[v] * (members - inside[v]);
                inside[parent[v]] += inside[v];
            }
        }
        return cost;
    }
};
