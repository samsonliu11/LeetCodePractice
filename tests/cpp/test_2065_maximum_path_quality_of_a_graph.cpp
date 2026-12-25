#include "test_util.h"

#include "../../C++/2065-maximum-path-quality-of-a-graph.cpp"

// Layered DP over (time, node, set of visited nodes).
static int brute(const vector<int>& values, const vector<vector<int>>& edges, int limit) {
    const int n = values.size();
    vector<set<pair<int, int>>> at(limit + 1);
    at[0].insert({0, 1});
    int best = 0;
    for (int t = 0; t <= limit; ++t) {
        for (const auto& [node, mask] : at[t]) {
            int quality = 0;
            for (int v = 0; v < n; ++v) quality += mask >> v & 1 ? values[v] : 0;
            if (node == 0) best = max(best, quality);
            for (const auto& edge : edges) {
                for (int side : {0, 1}) {
                    if (edge[side] != node || t + edge[2] > limit) continue;
                    at[t + edge[2]].insert({edge[1 - side], mask | 1 << edge[1 - side]});
                }
            }
        }
    }
    return best;
}

int main() {
    const auto solve = [](vector<int> values, vector<vector<int>> edges, int maxTime) {
        return Solution().maximalPathQuality(values, edges, maxTime);
    };
    CHECK_EQ(solve({0, 32, 10, 43}, {{0, 1, 10}, {1, 2, 15}, {0, 3, 10}}, 49), 75);
    CHECK_EQ(solve({5, 10, 15, 20}, {{0, 1, 10}, {1, 2, 10}, {0, 3, 10}}, 30), 25);
    CHECK_EQ(solve({1, 2, 3, 4}, {{0, 1, 10}, {1, 2, 11}, {2, 3, 12}, {1, 3, 13}}, 50), 7);
    CHECK_EQ(solve({5}, {}, 10), 5);
    for (int round = 0; round < 500; ++round) {
        const int n = test::rand_int(1, 7);
        vector<int> degree(n);
        vector<vector<int>> edges;
        for (int u = 0; u < n; ++u) {
            for (int v = u + 1; v < n; ++v) {
                if (test::rand_int(0, 1) || degree[u] == 4 || degree[v] == 4) continue;
                edges.push_back({u, v, test::rand_int(10, 30)});
                ++degree[u];
                ++degree[v];
            }
        }
        const auto values = test::rand_ints(n, 0, 20);
        const int limit = test::rand_int(10, 100);
        CHECK_EQ(solve(values, edges, limit), brute(values, edges, limit));
    }
    // A 4-regular ring lattice with the shortest legal edges.
    vector<vector<int>> ring;
    for (int v = 0; v < 1000; ++v) {
        for (int step : {1, 2}) {
            const int to = (v + step) % 1000;
            ring.push_back({min(v, to), max(v, to), 10});
        }
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<int>(1000, 100000000), ring, 100), 1000000000);
    }), 1000);
    return test::finish("2065");
}
