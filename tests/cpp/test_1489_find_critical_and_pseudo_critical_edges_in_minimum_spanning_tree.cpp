#include "test_util.h"

#include "../../C++/1489-find-critical-and-pseudo-critical-edges-in-minimum-spanning-tree.cpp"

// Enumerates every spanning tree and classifies edges by membership in the lightest ones.
static vector<vector<int>> brute(int n, const vector<vector<int>>& edges) {
    int best = INT_MAX, common = 0, any = 0;
    for (int mask = 0; mask < (1 << edges.size()); ++mask) {
        if (__builtin_popcount(mask) != n - 1) continue;
        vector<int> group(n);
        iota(group.begin(), group.end(), 0);
        int weight = 0;
        for (size_t i = 0; i < edges.size(); ++i) {
            if (!(mask >> i & 1)) continue;
            weight += edges[i][2];
            const int from = group[edges[i][0]], to = group[edges[i][1]];
            for (int& g : group) if (g == from) g = to;
        }
        if (count(group.begin(), group.end(), group[0]) != n || weight > best) continue;
        if (weight < best) {
            best = weight;
            common = any = mask;
        }
        common &= mask;
        any |= mask;
    }
    vector<vector<int>> result(2);
    for (int i = 0; i < static_cast<int>(edges.size()); ++i) {
        if (common >> i & 1) result[0].push_back(i);
        else if (any >> i & 1) result[1].push_back(i);
    }
    return result;
}

static vector<vector<int>> random_graph(int n, size_t limit, int maxWeight) {
    vector<vector<int>> tree, rest;
    for (int b = 1; b < n; ++b) {
        const int parent = test::rand_int(0, b - 1);
        for (int a = 0; a < b; ++a) (a == parent ? tree : rest).push_back({a, b, test::rand_int(1, maxWeight)});
    }
    shuffle(rest.begin(), rest.end(), test::rng());
    for (size_t i = 0; i < rest.size() && tree.size() < limit; ++i) tree.push_back(rest[i]);
    shuffle(tree.begin(), tree.end(), test::rng());
    return tree;
}

int main() {
    const auto solve = [](int n, vector<vector<int>> edges) {
        auto result = Solution().findCriticalAndPseudoCriticalEdges(n, edges);
        for (auto& ids : result) sort(ids.begin(), ids.end());
        return result;
    };
    CHECK_EQ(solve(5, {{0, 1, 1}, {1, 2, 1}, {2, 3, 2}, {0, 3, 2}, {0, 4, 3}, {3, 4, 3}, {1, 4, 6}}),
             (vector<vector<int>>{{0, 1}, {2, 3, 4, 5}}));
    CHECK_EQ(solve(4, {{0, 1, 1}, {1, 2, 1}, {2, 3, 1}, {0, 3, 1}}), (vector<vector<int>>{{}, {0, 1, 2, 3}}));
    for (int round = 0; round < 400; ++round) {
        const int n = test::rand_int(2, 6);
        const auto edges = random_graph(n, test::rand_int(n - 1, 10), test::rand_int(1, 4));
        CHECK_EQ(solve(n, edges), brute(n, edges));
    }
    const auto large = random_graph(100, 200, 1000);
    const double ms = test::elapsed_ms([&] { CHECK(solve(100, large).size() == 2); });
    CHECK_FAST(ms, 500);
    return test::finish("1489");
}
