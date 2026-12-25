// Time: O((n + m) log m)
// Space: O(n + m)
// Topic: Binary Search, Topological Sort, Dynamic Programming, Graph
class Solution {
public:
    int findMaxPathScore(vector<vector<int>>& edges, vector<bool>& online, long long k) {
        const int n = online.size();
        vector<int> start(n + 1), pending(n), costs;
        for (const auto& edge : edges) {
            ++start[edge[0] + 1];
            ++pending[edge[1]];
        }
        partial_sum(start.begin(), start.end(), start.begin());
        vector<pair<int, int>> out(edges.size());
        auto slot = start;
        for (const auto& edge : edges) {
            out[slot[edge[0]]++] = {edge[1], edge[2]};
            if (online[edge[0]] && online[edge[1]]) costs.push_back(edge[2]);
        }
        vector<int> order;
        for (int v = 0; v < n; ++v) {
            if (!pending[v]) order.push_back(v);
        }
        for (size_t i = 0; i < order.size(); ++i) {
            for (int e = start[order[i]]; e < start[order[i] + 1]; ++e) {
                if (!--pending[out[e].first]) order.push_back(out[e].first);
            }
        }
        constexpr long long kFar = LLONG_MAX / 2;
        vector<long long> total(n);
        // Cheapest path using only online cities and edges costing at least floor.
        const auto feasible = [&](int floor) {
            fill(total.begin(), total.end(), kFar);
            total[0] = 0;
            for (const int v : order) {
                if (!online[v] || total[v] > k) continue;
                for (int e = start[v]; e < start[v + 1]; ++e) {
                    const auto [to, cost] = out[e];
                    if (cost >= floor) total[to] = min(total[to], total[v] + cost);
                }
            }
            return total[n - 1] <= k;
        };
        sort(costs.begin(), costs.end());
        int low = 0, high = costs.size();
        while (low < high) {
            const int mid = (low + high) / 2;
            if (feasible(costs[mid])) low = mid + 1;
            else high = mid;
        }
        return low ? costs[low - 1] : -1;
    }
};
