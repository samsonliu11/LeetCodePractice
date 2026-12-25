#include "test_util.h"

#include "../../C++/3553-minimum-weighted-subgraph-with-the-required-paths-ii.cpp"

static vector<int> solve(vector<vector<int>> edges, vector<vector<int>> queries) {
    return Solution().minimumWeight(edges, queries);
}

int main() {
    CHECK_EQ(solve({{0, 1, 2}, {1, 2, 3}, {1, 3, 5}, {1, 4, 4}, {2, 5, 6}}, {{2, 3, 4}, {0, 2, 5}}), (vector<int>{12, 11}));
    CHECK_EQ(solve({{1, 0, 8}, {0, 2, 7}}, {{0, 1, 2}}), (vector<int>{15}));
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(3, 12);
        vector<vector<int>> edges, queries;
        for (int v = 1; v < n; ++v) edges.push_back({v, test::rand_int(max(0, v - 4), v - 1), test::rand_int(1, 9)});
        vector<int> expected;
        for (int i = 0; i < 6; ++i) {
            vector<int> pick(n);
            iota(pick.begin(), pick.end(), 0);
            shuffle(pick.begin(), pick.end(), test::rng());
            pick.resize(3);
            queries.push_back(pick);
            // An edge is needed when it separates the three nodes; subtrees have larger labels.
            int sum = 0;
            for (const auto& e : edges) {
                vector<bool> below(n);
                below[e[0]] = true;
                for (const auto& f : edges) below[f[0]] = below[f[0]] || below[f[1]];
                const int inside = below[pick[0]] + below[pick[1]] + below[pick[2]];
                if (inside % 3) sum += e[2];
            }
            expected.push_back(sum);
        }
        shuffle(edges.begin(), edges.end(), test::rng());
        CHECK_EQ(solve(edges, queries), expected);
    }
    vector<vector<int>> path;
    for (int v = 1; v < 100000; ++v) path.push_back({v - 1, v, 10000});
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(path, vector<vector<int>>(100000, {99999, 50000, 0}))[7] == 999990000);
    }), 400);
    return test::finish("3553");
}
