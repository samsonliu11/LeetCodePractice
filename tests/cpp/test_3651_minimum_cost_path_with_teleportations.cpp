#include "test_util.h"

#include "../../C++/3651-minimum-cost-path-with-teleportations.cpp"

static int solve(vector<vector<int>> grid, int k) {
    return Solution().minCost(grid, k);
}

int main() {
    CHECK_EQ(solve({{1, 3, 3}, {2, 5, 4}, {4, 3, 5}}, 2), 7);
    CHECK_EQ(solve({{1, 2}, {2, 3}, {3, 4}}, 1), 9);
    for (int round = 0; round < 500; ++round) {
        const int m = test::rand_int(2, 4), n = test::rand_int(2, 4), k = test::rand_int(0, 3), cells = m * n;
        const auto grid = test::rand_grid(m, n, 0, 9);
        vector<vector<int>> cost(k + 1, vector<int>(cells, 1000000));
        cost[0][0] = 0;
        for (bool changed = true; changed;) {
            changed = false;
            const auto relax = [&](int used, int cell, int value) {
                if (value < cost[used][cell]) cost[used][cell] = value, changed = true;
            };
            for (int used = 0; used <= k; ++used) {
                for (int a = 0; a < cells; ++a) {
                    const int r = a / n, c = a % n;
                    if (r + 1 < m) relax(used, a + n, cost[used][a] + grid[r + 1][c]);
                    if (c + 1 < n) relax(used, a + 1, cost[used][a] + grid[r][c + 1]);
                    for (int b = 0; b < cells && used < k; ++b) {
                        if (grid[b / n][b % n] <= grid[r][c]) relax(used + 1, b, cost[used][a]);
                    }
                }
            }
        }
        int expected = INT_MAX;
        for (int used = 0; used <= k; ++used) expected = min(expected, cost[used][cells - 1]);
        CHECK_EQ(solve(grid, k), expected);
    }
    return test::finish("3651");
}
