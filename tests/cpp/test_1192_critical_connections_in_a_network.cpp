#include "test_util.h"

#include "../../C++/1192-critical-connections-in-a-network.cpp"

static bool connected(int n, const vector<vector<int>>& edges, size_t skipped) {
    vector<int> group(n);
    iota(group.begin(), group.end(), 0);
    for (size_t i = 0; i < edges.size(); ++i) {
        if (i == skipped) continue;
        const int from = group[edges[i][0]], to = group[edges[i][1]];
        for (int& g : group) if (g == from) g = to;
    }
    return count(group.begin(), group.end(), group[0]) == n;
}

static vector<vector<int>> normalized(vector<vector<int>> edges) {
    for (auto& edge : edges) sort(edge.begin(), edge.end());
    sort(edges.begin(), edges.end());
    return edges;
}

int main() {
    const auto solve = [](int n, vector<vector<int>> edges) {
        return normalized(Solution().criticalConnections(n, edges));
    };
    CHECK_EQ(solve(4, {{0, 1}, {1, 2}, {2, 0}, {1, 3}}), (vector<vector<int>>{{1, 3}}));
    CHECK_EQ(solve(2, {{0, 1}}), (vector<vector<int>>{{0, 1}}));
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(2, 9);
        set<pair<int, int>> used;
        for (int v = 1; v < n; ++v) used.emplace(test::rand_int(0, v - 1), v);
        for (int extra = test::rand_int(0, 6); extra > 0; --extra) {
            const int a = test::rand_int(0, n - 1), b = test::rand_int(0, n - 1);
            if (a != b) used.emplace(min(a, b), max(a, b));
        }
        vector<vector<int>> edges, expected;
        for (const auto& [a, b] : used) {
            if (test::rand_int(0, 1)) edges.push_back({a, b});
            else edges.push_back({b, a});
        }
        shuffle(edges.begin(), edges.end(), test::rng());
        for (size_t i = 0; i < edges.size(); ++i) {
            if (!connected(n, edges, i)) expected.push_back(edges[i]);
        }
        CHECK_EQ(solve(n, edges), normalized(expected));
    }
    // A 10^5-node path is the deepest possible traversal.
    vector<vector<int>> path;
    for (int v = 1; v < 100000; ++v) path.push_back({v - 1, v});
    CHECK_EQ(static_cast<int>(solve(100000, path).size()), 99999);
    path.push_back({99999, 0});
    CHECK(solve(100000, path).empty());
    return test::finish("1192");
}
