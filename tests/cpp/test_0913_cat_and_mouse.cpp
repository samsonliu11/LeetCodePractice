#include "test_util.h"
#include "../../C++/0913-cat-and-mouse.cpp"

// Fixed-point iteration over all states until no outcome changes.
static int brute(const vector<vector<int>>& g) {
    const int n = g.size();
    vector<vector<array<int, 2>>> r(n, vector<array<int, 2>>(n, {0, 0}));
    for (int c = 1; c < n; ++c)
        for (int t = 0; t < 2; ++t) r[0][c][t] = 1, r[c][c][t] = 2;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int m = 1; m < n; ++m) {
            for (int c = 1; c < n; ++c) {
                if (m == c) continue;
                if (!r[m][c][0]) {
                    bool any_win = false, all_lose = true;
                    for (int x : g[m]) {
                        any_win |= r[x][c][1] == 1;
                        all_lose &= r[x][c][1] == 2;
                    }
                    const int v = any_win ? 1 : all_lose ? 2 : 0;
                    if (v) r[m][c][0] = v, changed = true;
                }
                if (!r[m][c][1]) {
                    bool any_win = false, all_lose = true;
                    for (int x : g[c]) {
                        if (x == 0) continue;
                        any_win |= r[m][x][0] == 2;
                        all_lose &= r[m][x][0] == 1;
                    }
                    const int v = any_win ? 2 : all_lose ? 1 : 0;
                    if (v) r[m][c][1] = v, changed = true;
                }
            }
        }
    }
    return r[1][2][0];
}

static vector<vector<int>> random_graph(int n) {
    vector<set<int>> adj(n);
    auto add = [&](int a, int b) { adj[a].insert(b), adj[b].insert(a); };
    const int extra = test::rand_int(0, n * (n - 1) / 2);
    for (int i = 0; i < extra; ++i) {
        const int a = test::rand_int(0, n - 1), b = test::rand_int(0, n - 1);
        if (a != b) add(a, b);
    }
    if (adj[0].empty()) add(0, test::rand_int(1, n - 1));
    for (int v = 1; v < n; ++v) {
        bool has_nonzero = false;
        for (int x : adj[v]) has_nonzero |= x != 0;
        if (!has_nonzero) {
            int u = test::rand_int(1, n - 2);
            if (u >= v) ++u;
            add(v, u);
        }
    }
    vector<vector<int>> g(n);
    for (int v = 0; v < n; ++v) g[v].assign(adj[v].begin(), adj[v].end());
    return g;
}

int main() {
    vector<vector<int>> a = {{2, 5}, {3}, {0, 4, 5}, {1, 4, 5}, {2, 3}, {0, 2, 3}};
    CHECK_EQ(Solution().catMouseGame(a), 0);
    vector<vector<int>> b = {{1, 3}, {0}, {3}, {0, 2}};
    CHECK_EQ(Solution().catMouseGame(b), 1);

    vector<vector<int>> cat_blocks = {{2}, {2}, {0, 1}};
    CHECK_EQ(Solution().catMouseGame(cat_blocks), 2);
    vector<vector<int>> triangle = {{1, 2}, {0, 2}, {0, 1}};
    CHECK_EQ(Solution().catMouseGame(triangle), 1);

    for (int iter = 0; iter < 1500; ++iter) {
        auto g = random_graph(test::rand_int(3, 9));
        auto copy = g;
        CHECK_EQ(Solution().catMouseGame(copy), brute(g));
    }

    vector<vector<int>> complete(50);
    for (int i = 0; i < 50; ++i)
        for (int j = 0; j < 50; ++j)
            if (i != j) complete[i].push_back(j);
    auto dense = random_graph(50);
    auto dense_copy = dense;
    int got = -1;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 20; ++rep) got = Solution().catMouseGame(complete);
    });
    CHECK_EQ(got, 1);
    CHECK_EQ(Solution().catMouseGame(dense_copy), brute(dense));
    CHECK_FAST(ms, 4000);

    return test::finish("0913");
}
