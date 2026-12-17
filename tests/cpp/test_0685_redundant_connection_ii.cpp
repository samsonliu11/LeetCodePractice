#include "test_util.h"
#include "../../C++/0685-redundant-connection-ii.cpp"

static bool is_rooted_tree(const vector<vector<int>>& edges, int skip, int n) {
    vector<int> indeg(n + 1, 0);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < static_cast<int>(edges.size()); ++i) {
        if (i == skip) continue;
        ++indeg[edges[i][1]];
        adj[edges[i][0]].push_back(edges[i][1]);
    }
    int root = -1;
    for (int v = 1; v <= n; ++v) {
        if (indeg[v] == 0) {
            if (root != -1) return false;
            root = v;
        } else if (indeg[v] > 1) {
            return false;
        }
    }
    if (root == -1) return false;
    vector<bool> seen(n + 1, false);
    vector<int> stack = {root};
    seen[root] = true;
    int count = 1;
    while (!stack.empty()) {
        const int u = stack.back();
        stack.pop_back();
        for (int v : adj[u]) {
            if (!seen[v]) {
                seen[v] = true;
                ++count;
                stack.push_back(v);
            }
        }
    }
    return count == n;
}

static vector<int> brute(const vector<vector<int>>& edges) {
    const int n = edges.size();
    for (int i = n - 1; i >= 0; --i)
        if (is_rooted_tree(edges, i, n)) return edges[i];
    return {};
}

static vector<vector<int>> random_case(int n) {
    vector<int> label(n);
    iota(label.begin(), label.end(), 1);
    shuffle(label.begin(), label.end(), test::rng());
    vector<vector<int>> edges;
    set<pair<int, int>> used;
    for (int i = 1; i < n; ++i) {
        const int p = label[test::rand_int(0, i - 1)];
        edges.push_back({p, label[i]});
        used.insert({p, label[i]});
    }
    while (true) {
        const int u = test::rand_int(1, n), v = test::rand_int(1, n);
        if (u != v && !used.count({u, v})) {
            edges.push_back({u, v});
            break;
        }
    }
    shuffle(edges.begin(), edges.end(), test::rng());
    return edges;
}

int main() {
    vector<vector<int>> a = {{1, 2}, {1, 3}, {2, 3}};
    CHECK_EQ(Solution().findRedundantDirectedConnection(a), (vector<int>{2, 3}));
    vector<vector<int>> b = {{1, 2}, {2, 3}, {3, 4}, {4, 1}, {1, 5}};
    CHECK_EQ(Solution().findRedundantDirectedConnection(b), (vector<int>{4, 1}));

    vector<vector<int>> cycle_and_two_parents = {{2, 1}, {3, 1}, {4, 2}, {1, 4}};
    CHECK_EQ(Solution().findRedundantDirectedConnection(cycle_and_two_parents), (vector<int>{2, 1}));
    vector<vector<int>> back_to_root = {{1, 2}, {2, 3}, {3, 1}};
    CHECK_EQ(Solution().findRedundantDirectedConnection(back_to_root), (vector<int>{3, 1}));

    for (int iter = 0; iter < 3000; ++iter) {
        auto edges = random_case(test::rand_int(3, 12));
        auto copy = edges;
        CHECK_EQ(Solution().findRedundantDirectedConnection(copy), brute(edges));
    }

    vector<vector<int>> chain;
    for (int i = 1; i < 1000; ++i) chain.push_back({i, i + 1});
    chain.push_back({1000, 1});
    vector<int> got;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 200; ++rep) got = Solution().findRedundantDirectedConnection(chain);
    });
    CHECK_EQ(got, (vector<int>{1000, 1}));
    auto big = random_case(1000);
    auto big_copy = big;
    CHECK_EQ(Solution().findRedundantDirectedConnection(big_copy), brute(big));
    CHECK_FAST(ms, 2000);

    return test::finish("0685");
}
