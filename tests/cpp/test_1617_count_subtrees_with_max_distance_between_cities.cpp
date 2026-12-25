#include "test_util.h"

#include "../../C++/1617-count-subtrees-with-max-distance-between-cities.cpp"

static vector<int> brute(int n, const vector<vector<int>>& edges) {
    vector<int> count(n - 1);
    for (int mask = 1; mask < 1 << n; ++mask) {
        vector<vector<int>> dist(n, vector<int>(n, 100));
        for (int i = 0; i < n; ++i) dist[i][i] = 0;
        for (const auto& edge : edges) {
            const int u = edge[0] - 1, v = edge[1] - 1;
            if (mask >> u & 1 && mask >> v & 1) dist[u][v] = dist[v][u] = 1;
        }
        int longest = 0;
        for (int k = 0; k < n; ++k) {
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (mask >> i & 1 && mask >> j & 1) longest = max(longest, dist[i][j]);
            }
        }
        if (longest > 0 && longest < 100) ++count[longest - 1];
    }
    return count;
}

static vector<vector<int>> random_edges(int n) {
    vector<vector<int>> edges;
    for (int v = 2; v <= n; ++v) edges.push_back({v, test::rand_int(max(1, v - 3), v - 1)});
    return edges;
}

int main() {
    const auto solve = [](int n, vector<vector<int>> edges) {
        return Solution().countSubgraphsForEachDiameter(n, edges);
    };
    CHECK_EQ(solve(4, {{1, 2}, {2, 3}, {2, 4}}), (vector<int>{3, 4, 0}));
    CHECK_EQ(solve(2, {{1, 2}}), (vector<int>{1}));
    CHECK_EQ(solve(3, {{1, 2}, {2, 3}}), (vector<int>{2, 1}));
    for (int round = 0; round < 150; ++round) {
        const int n = test::rand_int(2, 7);
        const auto edges = random_edges(n);
        CHECK_EQ(solve(n, edges), brute(n, edges));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        const auto count = solve(15, random_edges(15));
        CHECK_EQ(count[0], 14);
    }), 200);
    return test::finish("1617");
}
