#include "test_util.h"

#include "../../C++/1761-minimum-degree-of-a-connected-trio-in-a-graph.cpp"

static int brute(const vector<vector<int>>& edges) {
    int best = -1;
    const int m = edges.size();
    for (int i = 0; i < m; ++i) {
        for (int j = i + 1; j < m; ++j) {
            for (int k = j + 1; k < m; ++k) {
                set<int> trio;
                for (int e : {i, j, k}) trio.insert(edges[e].begin(), edges[e].end());
                if (trio.size() != 3) continue;
                int crossing = 0;
                for (const auto& edge : edges) crossing += trio.count(edge[0]) != trio.count(edge[1]);
                if (best < 0 || crossing < best) best = crossing;
            }
        }
    }
    return best;
}

int main() {
    const auto solve = [](int n, vector<vector<int>> edges) {
        return Solution().minTrioDegree(n, edges);
    };
    CHECK_EQ(solve(6, {{1, 2}, {1, 3}, {3, 2}, {4, 1}, {5, 2}, {3, 6}}), 3);
    CHECK_EQ(solve(7, {{1, 3}, {4, 1}, {4, 3}, {2, 5}, {5, 6}, {6, 7}, {7, 5}, {2, 6}}), 0);
    CHECK_EQ(solve(2, {{1, 2}}), -1);
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(2, 7), odds = test::rand_int(1, 3);
        vector<vector<int>> edges{{2, 1}};
        for (int u = 1; u <= n; ++u) {
            for (int v = u + 1; v <= n; ++v) {
                if (v > 2 && test::rand_int(0, 3) < odds) edges.push_back({u, v});
            }
        }
        CHECK_EQ(solve(n, edges), brute(edges));
    }
    vector<vector<int>> complete;
    for (int u = 1; u <= 400; ++u) {
        for (int v = u + 1; v <= 400; ++v) complete.push_back({u, v});
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(400, complete), 3 * 397); }), 500);
    return test::finish("1761");
}
