#include "test_util.h"

#include "../../C++/4003-minimum-cost-path-with-alternating-directions-iii.cpp"

static long long solve(int m, int n, vector<vector<int>> penalty) {
    return Solution().minCost(m, n, penalty);
}

static long long brute(int m, int n, const vector<vector<int>>& penalty) {
    vector<vector<array<long long, 2>>> best(m, vector<array<long long, 2>>(n, {1000000000, 1000000000}));
    best[0][0][0] = 1;
    for (bool changed = true; changed;) {
        changed = false;
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                for (int p = 0; p < 2; ++p) {
                    const int dr[] = {0, 1, 0, -1, 0}, dc[] = {1, 0, -1, 0, 0};
                    for (int d = 0; d < 5; ++d) {
                        const int y = r + dr[d], x = c + dc[d];
                        if (y < 0 || y >= m || x < 0 || x >= n) continue;
                        long long cost = best[r][c][p] + (d < 4 ? (y + 1) * (x + 1) : 0);
                        if (d / 2 != p) cost += penalty[r][c];
                        if (cost < best[y][x][1 - p]) best[y][x][1 - p] = cost, changed = true;
                    }
                }
            }
        }
    }
    return min(best[m - 1][n - 1][0], best[m - 1][n - 1][1]);
}

int main() {
    CHECK_EQ(solve(2, 2, {{5, 3}, {1, 4}}), 8LL);
    CHECK_EQ(solve(2, 2, {{0, 7}, {3, 2}}), 7LL);
    CHECK_EQ(solve(2, 3, {{8, 0, 9}, {7, 4, 1}}), 12LL);
    for (int round = 0; round < 1500; ++round) {
        const int m = test::rand_int(1, 5), n = test::rand_int(m == 1 ? 2 : 1, 5);
        const auto penalty = test::rand_grid(m, n, 0, test::rand_int(0, 40));
        CHECK_EQ(solve(m, n, penalty), brute(m, n, penalty));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(316, 316, test::rand_grid(316, 316, 0, 100000)) > 0);
        CHECK_EQ(solve(1, 100000, vector<vector<int>>(1, vector<int>(100000))), 5000050000LL);
    }), 700);
    return test::finish("4003");
}
