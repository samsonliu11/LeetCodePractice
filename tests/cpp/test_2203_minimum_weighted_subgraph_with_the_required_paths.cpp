#include "test_util.h"
#include "../../C++/2203-minimum-weighted-subgraph-with-the-required-paths.cpp"

static bool reaches(int n, const vector<vector<int>>& edges, int mask, int from, int to) {
    vector<bool> seen(n, false);
    vector<int> stack = {from};
    seen[from] = true;
    while (!stack.empty()) {
        const int u = stack.back();
        stack.pop_back();
        for (int i = 0; i < static_cast<int>(edges.size()); ++i) {
            if ((mask >> i & 1) && edges[i][0] == u && !seen[edges[i][1]]) {
                seen[edges[i][1]] = true;
                stack.push_back(edges[i][1]);
            }
        }
    }
    return seen[to];
}

// Tries every edge subset directly, as the problem defines the answer.
static long long brute(int n, const vector<vector<int>>& edges, int s1, int s2, int d) {
    long long best = -1;
    for (int mask = 0; mask < (1 << edges.size()); ++mask) {
        if (!reaches(n, edges, mask, s1, d) || !reaches(n, edges, mask, s2, d)) continue;
        long long w = 0;
        for (int i = 0; i < static_cast<int>(edges.size()); ++i)
            if (mask >> i & 1) w += edges[i][2];
        if (best == -1 || w < best) best = w;
    }
    return best;
}

int main() {
    vector<vector<int>> a = {{0, 2, 2}, {0, 5, 6}, {1, 0, 3}, {1, 4, 5}, {2, 1, 1},
                             {2, 3, 3}, {2, 3, 4}, {3, 4, 2}, {4, 5, 1}};
    CHECK_EQ(Solution().minimumWeight(6, a, 0, 1, 5), 9LL);
    vector<vector<int>> b = {{0, 1, 1}, {2, 1, 1}};
    CHECK_EQ(Solution().minimumWeight(3, b, 0, 1, 2), -1LL);

    vector<vector<int>> none;
    CHECK_EQ(Solution().minimumWeight(3, none, 0, 1, 2), -1LL);
    vector<vector<int>> via_src = {{0, 1, 100000}, {1, 2, 100000}};
    CHECK_EQ(Solution().minimumWeight(3, via_src, 0, 1, 2), 200000LL);
    vector<vector<int>> direct = {{0, 2, 5}, {1, 2, 7}, {0, 1, 1}};
    CHECK_EQ(Solution().minimumWeight(3, direct, 0, 1, 2), 8LL);

    for (int iter = 0; iter < 800; ++iter) {
        const int n = test::rand_int(3, 6);
        const int m = test::rand_int(0, 8);
        vector<vector<int>> edges;
        for (int i = 0; i < m; ++i) {
            const int u = test::rand_int(0, n - 1);
            int v = test::rand_int(0, n - 2);
            if (v >= u) ++v;
            edges.push_back({u, v, test::rand_int(1, 10)});
        }
        vector<int> nodes(n);
        iota(nodes.begin(), nodes.end(), 0);
        shuffle(nodes.begin(), nodes.end(), test::rng());
        auto copy = edges;
        CHECK_EQ(Solution().minimumWeight(n, copy, nodes[0], nodes[1], nodes[2]),
                 brute(n, edges, nodes[0], nodes[1], nodes[2]));
    }

    const int n = 100000;
    vector<vector<int>> big;
    for (int i = 0; i + 1 < n; ++i) big.push_back({i, i + 1, 100000});
    big.push_back({n - 1, 0, 1});
    long long got = 0;
    const double ms = test::elapsed_ms([&] { got = Solution().minimumWeight(n, big, 0, 1, n - 1); });
    CHECK_EQ(got, 100000LL * (n - 1));
    CHECK_FAST(ms, 3000);

    return test::finish("2203");
}
