// Time: O((V + E) log E)
// Space: O(V + E)
// Topic: Graph, Dijkstra
class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> graph(n + 1);
        for (const vector<int>& edge : times) graph[edge[0]].emplace_back(edge[1], edge[2]);

        vector<int> delay(n + 1, INT_MAX);
        delay[0] = delay[k] = 0;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> frontier;
        frontier.emplace(0, k);
        while (!frontier.empty()) {
            const auto [distance, node] = frontier.top();
            frontier.pop();
            if (distance > delay[node]) continue;
            for (const auto& [next, weight] : graph[node]) {
                if (distance + weight < delay[next]) {
                    delay[next] = distance + weight;
                    frontier.emplace(delay[next], next);
                }
            }
        }
        const int slowest = *max_element(delay.begin(), delay.end());
        return slowest == INT_MAX ? -1 : slowest;
    }
};
