#include "test_util.h"

#include "../../C++/2203-minimum-weighted-subgraph-with-the-required-paths.cpp"

// Checks every edge subset for both required reachabilities.
static long long brute(int n, const vector<vector<int>>& edges, int src1, int src2, int dest) {
    const int count = edges.size();
    long long best = LLONG_MAX;
    for (int mask = 0; mask < 1 << count; ++mask) {
        long long weight = 0;
        for (int i = 0; i < count; ++i) weight += mask >> i & 1 ? edges[i][2] : 0;
        if (weight >= best) continue;
        int reach = 1 << dest;
        for (int pass = 0; pass < n; ++pass)
            for (int i = 0; i < count; ++i)
                if ((mask >> i & 1) && (reach >> edges[i][1] & 1)) reach |= 1 << edges[i][0];
        if ((reach >> src1 & 1) && (reach >> src2 & 1)) best = weight;
    }
    return best == LLONG_MAX ? -1 : best;
}

int main() {
    const auto solve = [](int n, vector<vector<int>> edges, int a, int b, int c) {
        return Solution().minimumWeight(n, edges, a, b, c);
    };
    CHECK_EQ(solve(6, {{0, 2, 2}, {0, 5, 6}, {1, 0, 3}, {1, 4, 5}, {2, 1, 1}, {2, 3, 3}, {2, 3, 4}, {3, 4, 2}, {4, 5, 1}}, 0, 1, 5), 9LL);
    CHECK_EQ(solve(3, {{0, 1, 1}, {2, 1, 1}}, 0, 1, 2), -1LL);
    CHECK_EQ(solve(3, {}, 0, 1, 2), -1LL);
    for (int round = 0; round < 600; ++round) {
        const int n = test::rand_int(3, 6), count = test::rand_int(0, 10);
        vector<vector<int>> edges;
        for (int i = 0; i < count; ++i) {
            const int u = test::rand_int(0, n - 1);
            edges.push_back({u, (u + test::rand_int(1, n - 1)) % n, test::rand_int(1, 9)});
        }
        vector<int> nodes(n);
        iota(nodes.begin(), nodes.end(), 0);
        shuffle(nodes.begin(), nodes.end(), test::rng());
        CHECK_EQ(solve(n, edges, nodes[0], nodes[1], nodes[2]), brute(n, edges, nodes[0], nodes[1], nodes[2]));
    }
    constexpr int kSize = 100000;
    vector<vector<int>> chain;
    for (int i = 0; i + 1 < kSize; ++i) chain.push_back({i, i + 1, 100000});
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(kSize, chain, 0, 1, kSize - 1), 9999900000LL); }), 600);
    return test::finish("2203");
}
