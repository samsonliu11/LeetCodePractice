#include "test_util.h"

#include "../../C++/3786-total-sum-of-interaction-cost-in-tree-groups.cpp"

static long long solve(int n, vector<vector<int>> edges, vector<int> group) {
    return Solution().interactionCosts(n, edges, group);
}

int main() {
    CHECK_EQ(solve(3, {{0, 1}, {1, 2}}, {1, 1, 1}), 4LL);
    CHECK_EQ(solve(3, {{0, 1}, {1, 2}}, {3, 2, 3}), 2LL);
    CHECK_EQ(solve(4, {{0, 1}, {0, 2}, {0, 3}}, {1, 1, 4, 4}), 3LL);
    CHECK_EQ(solve(2, {{0, 1}}, {9, 8}), 0LL);
    for (int round = 0; round < 1000; ++round) {
        const int n = test::rand_int(1, 12);
        const auto group = test::rand_ints(n, 1, test::rand_int(1, 20));
        vector<vector<int>> edges, d(n, vector<int>(n));
        long long expected = 0;
        for (int v = 1; v < n; ++v) {
            const int p = test::rand_int(0, v - 1);
            edges.push_back({p, v});
            for (int u = 0; u < v; ++u) {
                d[u][v] = d[v][u] = d[u][p] + 1;
                if (group[u] == group[v]) expected += d[u][v];
            }
        }
        CHECK_EQ(solve(n, edges, group), expected);
    }
    vector<vector<int>> path;
    for (int v = 1; v < 100000; ++v) path.push_back({v - 1, v});
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(100000, path, vector<int>(100000, 7)), 166666666650000LL);
    }), 150);
    return test::finish("3786");
}
