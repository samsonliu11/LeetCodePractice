#include "test_util.h"

#include "../../C++/0685-redundant-connection-ii.cpp"

static vector<int> brute(const vector<vector<int>>& edges) {
    const int n = edges.size();
    for (int skip = n - 1; skip >= 0; --skip) {
        vector<int> parent(n + 1);
        bool ok = true;
        for (int i = 0; i < n; ++i) {
            if (i == skip) continue;
            ok = ok && parent[edges[i][1]] == 0;
            parent[edges[i][1]] = edges[i][0];
        }
        // n - 1 edges with unique heads leave one root; every node must climb to it.
        for (int v = 1; ok && v <= n; ++v) {
            int at = v, steps = 0;
            while (parent[at] && steps <= n) at = parent[at], ++steps;
            ok = steps <= n;
        }
        if (ok) return edges[skip];
    }
    return {};
}

static vector<vector<int>> random_case(int n) {
    vector<int> label(n);
    iota(label.begin(), label.end(), 1);
    shuffle(label.begin(), label.end(), test::rng());
    vector<vector<int>> edges;
    for (int i = 1; i < n; ++i) edges.push_back({label[test::rand_int(0, i - 1)], label[i]});
    while (true) {
        const int u = test::rand_int(1, n), v = test::rand_int(1, n);
        if (u == v || count(edges.begin(), edges.end(), vector<int>{u, v})) continue;
        edges.push_back({u, v});
        break;
    }
    shuffle(edges.begin(), edges.end(), test::rng());
    return edges;
}

int main() {
    const auto solve = [](vector<vector<int>> edges) { return Solution().findRedundantDirectedConnection(edges); };
    CHECK_EQ(solve({{1, 2}, {1, 3}, {2, 3}}), (vector<int>{2, 3}));
    CHECK_EQ(solve({{1, 2}, {2, 3}, {3, 4}, {4, 1}, {1, 5}}), (vector<int>{4, 1}));
    CHECK_EQ(solve({{2, 1}, {3, 1}, {4, 2}, {1, 4}}), (vector<int>{2, 1}));
    for (int round = 0; round < 4000; ++round) {
        const auto edges = random_case(test::rand_int(3, 8));
        CHECK_EQ(solve(edges), brute(edges));
    }
    vector<vector<int>> ring;
    for (int i = 1; i <= 1000; ++i) ring.push_back({i, i % 1000 + 1});
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(ring), (vector<int>{1000, 1})); }), 10);
    return test::finish("0685");
}
