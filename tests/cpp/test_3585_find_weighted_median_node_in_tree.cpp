#include "test_util.h"

#include "../../C++/3585-find-weighted-median-node-in-tree.cpp"

static vector<int> solve(int n, vector<vector<int>> edges, vector<vector<int>> queries) {
    return Solution().findMedian(n, edges, queries);
}

int main() {
    CHECK_EQ(solve(2, {{0, 1, 7}}, {{1, 0}, {0, 1}}), (vector<int>{0, 1}));
    CHECK_EQ(solve(3, {{0, 1, 2}, {2, 0, 4}}, {{0, 1}, {2, 0}, {1, 2}}), (vector<int>{1, 0, 2}));
    CHECK_EQ(solve(5, {{0, 1, 2}, {0, 2, 5}, {1, 3, 1}, {2, 4, 3}}, {{3, 4}, {1, 2}}), (vector<int>{2, 2}));
    for (int round = 0; round < 500; ++round) {
        const int n = test::rand_int(2, 12);
        vector<int> name(n), parent(n, -1), up(n);
        iota(name.begin(), name.end(), 0);
        shuffle(name.begin() + 1, name.end(), test::rng());
        vector<vector<int>> edges, queries;
        for (int v = 1; v < n; ++v) {
            const int a = name[v];
            parent[a] = name[test::rand_int(max(0, v - 3), v - 1)];
            up[a] = test::rand_int(1, 5);
            edges.push_back({a, parent[a], up[a]});
        }
        vector<int> expected;
        for (int u = 0; u < n; ++u) {
            for (int v = 0; v < n; ++v) {
                vector<int> path, tail;
                for (int x = u; x >= 0; x = parent[x]) path.push_back(x);
                for (int x = v; x >= 0; x = parent[x]) tail.push_back(x);
                int top = -1;
                while (!path.empty() && !tail.empty() && path.back() == tail.back()) {
                    top = path.back();
                    path.pop_back();
                    tail.pop_back();
                }
                path.push_back(top);
                path.insert(path.end(), tail.rbegin(), tail.rend());
                vector<int> sum{0};
                for (size_t i = 1; i < path.size(); ++i) {
                    sum.push_back(sum.back() + (parent[path[i]] == path[i - 1] ? up[path[i]] : up[path[i - 1]]));
                }
                size_t i = 0;
                while (2 * sum[i] < sum.back()) ++i;
                queries.push_back({u, v});
                expected.push_back(path[i]);
            }
        }
        CHECK_EQ(solve(n, edges, queries), expected);
    }
    vector<vector<int>> path;
    for (int v = 1; v < 100000; ++v) path.push_back({v - 1, v, 1000000000});
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(100000, path, vector<vector<int>>(100000, {99999, 0}))[0] == 49999);
        CHECK(solve(100000, path, vector<vector<int>>(100000, {0, 99999}))[0] == 50000);
    }), 1200);
    return test::finish("3585");
}
