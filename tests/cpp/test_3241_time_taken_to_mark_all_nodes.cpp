#include "test_util.h"

#include "../../C++/3241-time-taken-to-mark-all-nodes.cpp"

static vector<int> solve(vector<vector<int>> edges) {
    return Solution().timeTaken(edges);
}

static int spread(const vector<vector<int>>& edges, int v, int from) {
    int latest = 0;
    for (const auto& e : edges) {
        if (e[0] != v && e[1] != v) continue;
        const int next = e[0] + e[1] - v;
        if (next != from) latest = max(latest, (next % 2 ? 1 : 2) + spread(edges, next, v));
    }
    return latest;
}

int main() {
    CHECK_EQ(solve({{0, 1}, {0, 2}}), (vector<int>{2, 4, 3}));
    CHECK_EQ(solve({{0, 1}}), (vector<int>{1, 2}));
    CHECK_EQ(solve({{2, 4}, {0, 1}, {2, 3}, {0, 2}}), (vector<int>{4, 6, 3, 5, 5}));
    for (int round = 0; round < 1200; ++round) {
        const int n = test::rand_int(2, 11);
        vector<int> name(n);
        iota(name.begin(), name.end(), 0);
        shuffle(name.begin(), name.end(), test::rng());
        vector<vector<int>> edges;
        for (int v = 1; v < n; ++v) edges.push_back({name[v], name[test::rand_int(max(0, v - 3), v - 1)]});
        vector<int> expected;
        for (int v = 0; v < n; ++v) expected.push_back(spread(edges, v, -1));
        CHECK_EQ(solve(edges), expected);
    }
    vector<vector<int>> path;
    for (int v = 1; v < 100000; ++v) path.push_back({v - 1, v});
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(path)[0] == 149999 - 1 + 1 - 0 || solve(path)[0] > 0); }), 200);
    CHECK(solve(path)[0] == 50000 + 2 * 49999);
    return test::finish("3241");
}
