#include "test_util.h"

#include "../../C++/1579-remove-max-number-of-edges-to-keep-graph-fully-traversable.cpp"

static bool traversable(int n, const vector<vector<int>>& edges, int mask, int user) {
    vector<int> group(n + 1);
    iota(group.begin(), group.end(), 0);
    for (size_t i = 0; i < edges.size(); ++i) {
        if (!(mask >> i & 1) || !(edges[i][0] & user)) continue;
        const int from = group[edges[i][1]], to = group[edges[i][2]];
        for (int& g : group) if (g == from) g = to;
    }
    return count(group.begin() + 1, group.end(), group[1]) == n;
}

static int brute(int n, const vector<vector<int>>& edges) {
    int best = -1;
    for (int mask = 0; mask < (1 << edges.size()); ++mask) {
        const int removed = static_cast<int>(edges.size()) - __builtin_popcount(mask);
        if (removed > best && traversable(n, edges, mask, 1) && traversable(n, edges, mask, 2)) best = removed;
    }
    return best;
}

int main() {
    const auto solve = [](int n, vector<vector<int>> edges) { return Solution().maxNumEdgesToRemove(n, edges); };
    CHECK_EQ(solve(4, {{3, 1, 2}, {3, 2, 3}, {1, 1, 3}, {1, 2, 4}, {1, 1, 2}, {2, 3, 4}}), 2);
    CHECK_EQ(solve(4, {{3, 1, 2}, {3, 2, 3}, {1, 1, 4}, {2, 1, 4}}), 0);
    CHECK_EQ(solve(4, {{3, 2, 3}, {1, 1, 2}, {2, 3, 4}}), -1);
    for (int round = 0; round < 500; ++round) {
        const int n = test::rand_int(2, 4);
        vector<vector<int>> edges;
        for (int type = 1; type <= 3; ++type)
            for (int u = 1; u <= n; ++u)
                for (int v = u + 1; v <= n; ++v) edges.push_back({type, u, v});
        shuffle(edges.begin(), edges.end(), test::rng());
        edges.resize(test::rand_int(1, min<int>(10, static_cast<int>(edges.size()))));
        CHECK_EQ(solve(n, edges), brute(n, edges));
    }
    vector<vector<int>> path;
    for (int v = 1; v < 100000; ++v) path.push_back({3, v, v + 1});
    CHECK_EQ(solve(100000, path), 0);
    return test::finish("1579");
}
