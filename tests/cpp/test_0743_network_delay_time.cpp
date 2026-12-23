#include "test_util.h"

#include "../../C++/0743-network-delay-time.cpp"

static int brute(const vector<vector<int>>& times, int n, int k) {
    constexpr int kFar = 1000000;
    vector<vector<int>> d(n + 1, vector<int>(n + 1, kFar));
    for (int i = 1; i <= n; ++i) d[i][i] = 0;
    for (const auto& edge : times) d[edge[0]][edge[1]] = edge[2];
    for (int m = 1; m <= n; ++m)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) d[i][j] = min(d[i][j], d[i][m] + d[m][j]);
    const int slowest = *max_element(d[k].begin() + 1, d[k].end());
    return slowest == kFar ? -1 : slowest;
}

static vector<vector<int>> random_edges(int n, int percent, int maxWeight) {
    vector<vector<int>> times;
    for (int u = 1; u <= n; ++u)
        for (int v = 1; v <= n; ++v)
            if (u != v && test::rand_int(1, 100) <= percent) times.push_back({u, v, test::rand_int(0, maxWeight)});
    return times;
}

int main() {
    const auto solve = [](vector<vector<int>> times, int n, int k) {
        return Solution().networkDelayTime(times, n, k);
    };
    CHECK_EQ(solve({{2, 1, 1}, {2, 3, 1}, {3, 4, 1}}, 4, 2), 2);
    CHECK_EQ(solve({{1, 2, 1}}, 2, 1), 1);
    CHECK_EQ(solve({{1, 2, 1}}, 2, 2), -1);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(2, 7), k = test::rand_int(1, n);
        const auto times = random_edges(n, test::rand_int(20, 80), round % 2 ? 100 : 5);
        CHECK_EQ(solve(times, n, k), brute(times, n, k));
    }
    auto large = random_edges(100, 100, 100);
    large.resize(6000);
    CHECK_EQ(solve(large, 100, 1), brute(large, 100, 1));
    return test::finish("0743");
}
