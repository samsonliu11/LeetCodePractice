// Time: O(n * (n + r) log n) for r roads
// Space: O(n + r)
// Topic: Dijkstra, Graph, Heap
class Solution {
public:
    vector<int> minCost(int n, vector<int>& prices, vector<vector<int>>& roads) {
        vector<vector<array<long long, 3>>> graph(n);
        for (const auto& road : roads) {
            const long long cost = road[2], loaded = cost * road[3];
            graph[road[0]].push_back({road[1], cost, loaded});
            graph[road[1]].push_back({road[0], cost, loaded});
        }
        using Item = pair<long long, int>;
        // kind 1 travels empty and kind 2 loaded; trips costing the local price are never useful.
        const auto dijkstra = [&](int source, int kind, vector<long long>& distance) {
            distance.assign(n, prices[source]);
            distance[source] = 0;
            priority_queue<Item, vector<Item>, greater<>> pending;
            pending.emplace(0, source);
            while (!pending.empty()) {
                const auto [d, v] = pending.top();
                pending.pop();
                if (d > distance[v]) continue;
                for (const auto& road : graph[v]) {
                    const long long next = d + road[kind];
                    if (next >= distance[road[0]]) continue;
                    distance[road[0]] = next;
                    pending.emplace(next, static_cast<int>(road[0]));
                }
            }
        };
        vector<int> answer(n);
        vector<long long> empty, loaded;
        for (int i = 0; i < n; ++i) {
            dijkstra(i, 1, empty);
            dijkstra(i, 2, loaded);
            long long best = prices[i];
            for (int j = 0; j < n; ++j) best = min(best, empty[j] + prices[j] + loaded[j]);
            answer[i] = static_cast<int>(best);
        }
        return answer;
    }
};
