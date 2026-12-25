#include "test_util.h"

#include "../../C++/3515-shortest-path-in-a-weighted-tree.cpp"

static vector<int> solve(int n, vector<vector<int>> edges, vector<vector<int>> queries) {
    return Solution().treeQueries(n, edges, queries);
}

int main() {
    CHECK_EQ(solve(2, {{1, 2, 7}}, {{2, 2}, {1, 1, 2, 4}, {2, 2}}), (vector<int>{7, 4}));
    CHECK_EQ(solve(3, {{1, 2, 2}, {1, 3, 4}}, {{2, 1}, {2, 3}, {1, 1, 3, 7}, {2, 2}, {2, 3}}), (vector<int>{0, 4, 2, 7}));
    CHECK_EQ(solve(4, {{1, 2, 2}, {2, 3, 1}, {3, 4, 5}}, {{2, 4}, {2, 3}, {1, 2, 3, 3}, {2, 2}, {2, 3}}), (vector<int>{8, 3, 2, 5}));
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(1, 12);
        vector<int> name(n + 1), parent(n + 1), up(n + 1), expected;
        iota(name.begin(), name.end(), 0);
        shuffle(name.begin() + 2, name.end(), test::rng());
        vector<vector<int>> edges, queries;
        for (int v = 2; v <= n; ++v) {
            const int a = name[v], b = name[test::rand_int(max(1, v - 3), v - 1)];
            parent[a] = b;
            edges.push_back({a, b, up[a] = test::rand_int(1, 20)});
            if (test::rand_int(0, 1)) swap(edges.back()[0], edges.back()[1]);
        }
        auto weight = up;
        for (int i = 0; i < 15; ++i) {
            if (n > 1 && test::rand_int(0, 1)) {
                const int v = test::rand_int(2, n);
                queries.push_back({1, v, parent[v], weight[v] = test::rand_int(1, 20)});
                if (test::rand_int(0, 1)) swap(queries.back()[1], queries.back()[2]);
            } else {
                const int x = test::rand_int(1, n);
                queries.push_back({2, x});
                int sum = 0;
                for (int v = x; v != 1; v = parent[v]) sum += weight[v];
                expected.push_back(sum);
            }
        }
        CHECK_EQ(solve(n, edges, queries), expected);
    }
    vector<vector<int>> path, queries;
    for (int v = 2; v <= 100000; ++v) path.push_back({v - 1, v, 10000});
    for (int i = 0; i < 100000; ++i) queries.push_back(i % 2 ? vector<int>{2, 100000} : vector<int>{1, 1, 2, i % 9999 + 1});
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(100000, path, queries).size() == 50000); }), 300);
    return test::finish("3515");
}
