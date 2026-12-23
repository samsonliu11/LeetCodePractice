// Time: O(26 * (V + E))
// Space: O(26 * V + E)
// Topic: Topological Sort, Dynamic Programming
class Solution {
public:
    int largestPathValue(string colors, vector<vector<int>>& edges) {
        const int n = static_cast<int>(colors.size());
        vector<vector<int>> graph(n);
        vector<int> indegree(n, 0);
        for (const vector<int>& edge : edges) {
            graph[edge[0]].push_back(edge[1]);
            ++indegree[edge[1]];
        }

        // best[v][c] is the most nodes of color c on any path ending at v.
        vector<array<int, 26>> best(n, array<int, 26>{});
        vector<int> order;
        order.reserve(n);
        for (int node = 0; node < n; ++node) {
            if (indegree[node] == 0) order.push_back(node);
        }
        int answer = 0;
        for (size_t i = 0; i < order.size(); ++i) {
            const int node = order[i];
            answer = max(answer, ++best[node][colors[node] - 'a']);
            for (int next : graph[node]) {
                for (int color = 0; color < 26; ++color) {
                    best[next][color] = max(best[next][color], best[node][color]);
                }
                if (--indegree[next] == 0) order.push_back(next);
            }
        }
        return static_cast<int>(order.size()) == n ? answer : -1;
    }
};
