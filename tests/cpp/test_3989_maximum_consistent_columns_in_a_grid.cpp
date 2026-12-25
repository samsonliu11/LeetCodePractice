#include "test_util.h"

#include "../../C++/3989-maximum-consistent-columns-in-a-grid.cpp"

static int solve(vector<vector<int>> grid, int limit) {
    return Solution().maxConsistentColumns(grid, limit);
}

int main() {
    CHECK_EQ(solve({{-2, 0, 3}}, 2), 2);
    CHECK_EQ(solve({{1, -1, 1}, {2, 2, 2}}, 1), 2);
    CHECK_EQ(solve({{-5, 5}}, 9), 1);
    for (int round = 0; round < 600; ++round) {
        const int m = test::rand_int(1, 3), n = test::rand_int(1, 9), limit = test::rand_int(0, 6);
        const auto grid = test::rand_grid(m, n, -5, 5);
        int expected = 0;
        for (int mask = 1; mask < 1 << n; ++mask) {
            bool good = true;
            for (int b = 0, last = -1; b < n; ++b) {
                if (!(mask >> b & 1)) continue;
                for (int r = 0; r < m && last >= 0; ++r) good = good && abs(grid[r][b] - grid[r][last]) <= limit;
                last = b;
            }
            if (good) expected = max(expected, __builtin_popcount(static_cast<unsigned>(mask)));
        }
        CHECK_EQ(solve(grid, limit), expected);
    }
    return test::finish("3989");
}
