// Time: O((n + q) log n)
// Space: O(n log n)
// Topic: Fenwick Tree, Tree, Bitmask, Lowest Common Ancestor
class Solution {
public:
    vector<bool> palindromePath(int n, vector<vector<int>>& edges, string s, vector<string>& queries) {
        vector<vector<int>> graph(n);
        for (const auto& edge : edges) {
            graph[edge[0]].push_back(edge[1]);
            graph[edge[1]].push_back(edge[0]);
        }
        // Preorder positions start at 1; parents[0][i] is the position of the i-th node's parent.
        vector<int> place(n), above(n), node(n + 1), leave(n + 1), stack{0};
        vector<vector<int>> parents{{0}};
        while (!stack.empty()) {
            const int v = stack.back();
            stack.pop_back();
            place[v] = parents[0].size();
            node[place[v]] = v;
            parents[0].push_back(above[v]);
            for (const int child : graph[v]) {
                if (place[child]) continue;
                above[child] = place[v];
                stack.push_back(child);
            }
        }
        for (int i = n; i > 0; --i) {
            leave[i] = max(leave[i], i + 1);
            leave[parents[0][i]] = max(leave[parents[0][i]], leave[i]);
        }
        for (int span = 1; 2 * span <= n + 1; span *= 2) {
            const auto& half = parents.back();
            vector<int> full(n + 2 - 2 * span);
            for (size_t i = 0; i < full.size(); ++i) full[i] = min(half[i], half[i + span]);
            parents.push_back(std::move(full));
        }
        // Range xor over a subtree, point query: letter parities on the path from the root.
        vector<int> tree(n + 2);
        const auto toggle = [&](int v, int mask) {
            for (int i = place[v]; i <= n; i += i & -i) tree[i] ^= mask;
            for (int i = leave[place[v]]; i <= n; i += i & -i) tree[i] ^= mask;
        };
        const auto bit = [&](int v) { return 1 << (s[v] - 'a'); };
        for (int v = 0; v < n; ++v) toggle(v, bit(v));
        vector<bool> answer;
        for (const string& query : queries) {
            istringstream words(query);
            string kind;
            int u;
            words >> kind >> u;
            if (kind == "update") {
                char letter;
                words >> letter;
                const int before = bit(u);
                s[u] = letter;
                toggle(u, before ^ bit(u));
                continue;
            }
            int v;
            words >> v;
            const auto [low, high] = minmax({place[u], place[v]});
            int top = low;
            if (low < high) {
                const int level = 31 - __builtin_clz(high - low);
                top = min(parents[level][low + 1], parents[level][high - (1 << level) + 1]);
            }
            int mask = bit(node[top]);
            for (int i = low; i; i &= i - 1) mask ^= tree[i];
            for (int i = high; i; i &= i - 1) mask ^= tree[i];
            answer.push_back((mask & (mask - 1)) == 0);
        }
        return answer;
    }
};
