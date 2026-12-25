// Time: O(n)
// Space: O(n)
// Topic: Tree, Breadth-First Search, Dynamic Programming
class Solution {
public:
    vector<int> timeTaken(vector<vector<int>>& edges) {
        const int n = edges.size() + 1;
        vector<int> start(n + 1), link(2 * (n - 1));
        for (const auto& edge : edges) {
            ++start[edge[0]];
            ++start[edge[1]];
        }
        partial_sum(start.begin(), start.end(), start.begin());
        for (const auto& edge : edges) {
            link[--start[edge[0]]] = edge[1];
            link[--start[edge[1]]] = edge[0];
        }
        const auto cost = [](int v) { return v % 2 ? 1 : 2; };
        // Sums of node costs, both ends included, from one source.
        const auto sums = [&](int source) {
            vector<int> total(n), order{source};
            order.reserve(n);
            total[source] = cost(source);
            for (int i = 0; i < n; ++i) {
                const int v = order[i];
                for (int e = start[v]; e < start[v + 1]; ++e) {
                    if (total[link[e]]) continue;
                    total[link[e]] = total[v] + cost(link[e]);
                    order.push_back(link[e]);
                }
            }
            return total;
        };
        const auto farthest = [](const vector<int>& total) {
            return static_cast<int>(max_element(total.begin(), total.end()) - total.begin());
        };
        // The farthest node from anywhere is one end of a diameter.
        const auto first = sums(farthest(sums(0)));
        const auto second = sums(farthest(first));
        vector<int> times(n);
        for (int v = 0; v < n; ++v) times[v] = max(first[v], second[v]) - cost(v);
        return times;
    }
};
