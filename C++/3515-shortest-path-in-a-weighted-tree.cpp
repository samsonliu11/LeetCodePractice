// Time: O((n + q) log n)
// Space: O(n)
// Topic: Fenwick Tree, Tree, Depth-First Search
class Solution {
public:
    vector<int> treeQueries(int n, vector<vector<int>>& edges, vector<vector<int>>& queries) {
        vector<vector<pair<int, int>>> graph(n + 1);
        for (const auto& edge : edges) {
            graph[edge[0]].emplace_back(edge[1], edge[2]);
            graph[edge[1]].emplace_back(edge[0], edge[2]);
        }
        // Subtree of v occupies preorder positions [enter[v], leave[v]).
        vector<int> enter(n + 1), leave(n + 1), weight(n + 1), stack{1}, order;
        order.reserve(n);
        while (!stack.empty()) {
            const int v = stack.back();
            stack.pop_back();
            order.push_back(v);
            enter[v] = order.size();
            for (const auto& [child, w] : graph[v]) {
                if (enter[child]) continue;
                weight[child] = w;
                stack.push_back(child);
            }
        }
        for (int i = n - 1; i >= 0; --i) {
            const int v = order[i];
            leave[v] = max(leave[v], enter[v] + 1);
            for (const auto& [parent, w] : graph[v]) {
                if (enter[parent] < enter[v]) leave[parent] = max(leave[parent], leave[v]);
            }
        }
        vector<int> tree(n + 2);
        const auto add = [&](int v, int change) {
            for (int i = enter[v]; i <= n; i += i & -i) tree[i] += change;
            for (int i = leave[v]; i <= n; i += i & -i) tree[i] -= change;
        };
        for (int v = 2; v <= n; ++v) add(v, weight[v]);
        vector<int> answer;
        for (const auto& query : queries) {
            if (query[0] == 1) {
                const int child = enter[query[1]] > enter[query[2]] ? query[1] : query[2];
                add(child, query[3] - weight[child]);
                weight[child] = query[3];
            } else {
                int distance = 0;
                for (int i = enter[query[1]]; i; i &= i - 1) distance += tree[i];
                answer.push_back(distance);
            }
        }
        return answer;
    }
};
