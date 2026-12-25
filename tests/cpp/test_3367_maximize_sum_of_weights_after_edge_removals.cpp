#include "test_util.h"

#include "../../C++/3367-maximize-sum-of-weights-after-edge-removals.cpp"

static long long solve(vector<vector<int>> edges, int k) {
    return Solution().maximizeSumOfWeights(edges, k);
}

int main() {
    CHECK_EQ(solve({{0, 1, 4}, {0, 2, 2}, {2, 3, 12}, {2, 4, 6}}, 2), 22LL);
    CHECK_EQ(solve({{0, 1, 5}, {1, 2, 10}, {0, 3, 15}, {3, 4, 20}, {3, 5, 5}, {0, 6, 10}}, 3), 65LL);
    for (int round = 0; round < 1200; ++round) {
        const int n = test::rand_int(2, 10), k = test::rand_int(1, min(n - 1, 4));
        vector<vector<int>> edges;
        for (int v = 1; v < n; ++v) edges.push_back({v, test::rand_int(0, v - 1), test::rand_int(1, 15)});
        long long best = 0;
        for (int mask = 0; mask < 1 << (n - 1); ++mask) {
            vector<int> degree(n);
            long long sum = 0;
            for (int e = 0; e + 1 < n; ++e) {
                if (mask >> e & 1) ++degree[edges[e][0]], ++degree[edges[e][1]], sum += edges[e][2];
            }
            if (*max_element(degree.begin(), degree.end()) <= k) best = max(best, sum);
        }
        CHECK_EQ(solve(edges, k), best);
    }
    vector<vector<int>> path;
    for (int v = 1; v < 100000; ++v) path.push_back({v - 1, v, 1000000});
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(path, 1), 50000000000LL);
        CHECK_EQ(solve(path, 2), 99999000000LL);
    }), 300);
    return test::finish("3367");
}
