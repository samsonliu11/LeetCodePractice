#include "test_util.h"
#include "../../C++/1786-number-of-restricted-paths-from-first-to-last-node.cpp"

static int brute(int n, const vector<vector<int>>& edges) {
    const long long INF = LLONG_MAX / 4;
    vector<vector<long long>> d(n + 1, vector<long long>(n + 1, INF));
    for (int i = 1; i <= n; ++i) d[i][i] = 0;
    for (const auto& e : edges) d[e[0]][e[1]] = d[e[1]][e[0]] = min(d[e[0]][e[1]], 1LL * e[2]);
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    vector<vector<int>> adj(n + 1);
    for (const auto& e : edges) {
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);
    }
    long long count = 0;
    function<void(int)> dfs = [&](int u) {
        if (u == n) {
            ++count;
            return;
        }
        for (int v : adj[u]) {
            if (d[v][n] < d[u][n]) dfs(v);
        }
    };
    dfs(1);
    return static_cast<int>(count % 1'000'000'007);
}

static vector<vector<int>> random_graph(int n, int extra, int maxw) {
    vector<vector<int>> edges;
    set<pair<int, int>> used;
    for (int v = 2; v <= n; ++v) {
        const int u = test::rand_int(1, v - 1);
        used.insert({u, v});
        edges.push_back({u, v, test::rand_int(1, maxw)});
    }
    for (int t = 0; t < extra; ++t) {
        int u = test::rand_int(1, n), v = test::rand_int(1, n);
        if (u == v) continue;
        if (u > v) swap(u, v);
        if (!used.insert({u, v}).second) continue;
        edges.push_back({u, v, test::rand_int(1, maxw)});
    }
    return edges;
}

static int run(int n, vector<vector<int>> edges) { return Solution().countRestrictedPaths(n, edges); }

int main() {
    CHECK_EQ(run(5, {{1, 2, 3}, {1, 3, 3}, {2, 3, 1}, {1, 4, 2}, {5, 2, 2}, {3, 5, 1}, {5, 4, 10}}), 3);
    CHECK_EQ(run(7, {{1, 3, 1}, {4, 1, 2}, {7, 3, 4}, {2, 5, 3}, {5, 6, 1}, {6, 7, 2}, {7, 5, 3}, {2, 6, 4}}), 1);

    CHECK_EQ(run(1, {}), 1);
    CHECK_EQ(run(2, {{1, 2, 7}}), 1);
    CHECK_EQ(run(4, {{1, 2, 1}, {1, 3, 1}, {2, 4, 1}, {3, 4, 1}}), 2);
    CHECK_EQ(run(3, {{1, 2, 1}, {2, 3, 1}, {1, 3, 1}}), 1);

    for (int iter = 0; iter < 2000; ++iter) {
        const int n = test::rand_int(1, 10);
        const auto edges = random_graph(n, test::rand_int(0, 20), iter % 2 ? 3 : 100);
        CHECK_EQ(run(n, edges), brute(n, edges));
    }

    // A ladder of 4-cycles doubles the restricted path count at each rung.
    const int n = 20000;
    vector<vector<int>> ladder;
    for (int i = 1; i + 2 <= n; i += 2) {
        ladder.push_back({i, i + 1, 1});
        ladder.push_back({i, i + 2, 1});
        ladder.push_back({i + 1, i + 2, 1});
    }
    ladder.push_back({n - 1, n, 1});
    const auto rnd = random_graph(n, 20001, 100000);
    int a = 0;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 10; ++rep) {
            a = run(n, ladder);
            run(n, rnd);
        }
    });
    CHECK(a > 0);
    CHECK_FAST(ms, 2000.0);

    return test::finish("1786");
}
