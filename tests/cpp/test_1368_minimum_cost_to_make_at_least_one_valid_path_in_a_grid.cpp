#include "test_util.h"

#include "../../C++/1368-minimum-cost-to-make-at-least-one-valid-path-in-a-grid.cpp"

// Tries every assignment of signs and follows the resulting unique walk.
static int brute(const vector<vector<int>>& grid) {
    const int rows = grid.size(), cols = grid[0].size(), cells = rows * cols;
    int best = INT_MAX;
    for (int code = 0; code < 1 << (2 * cells); ++code) {
        int changed = 0, r = 0, c = 0;
        for (int i = 0; i < cells; ++i) changed += (code >> (2 * i) & 3) + 1 != grid[i / cols][i % cols];
        if (changed >= best) continue;
        for (int step = 0; step < cells; ++step) {
            if (r == rows - 1 && c == cols - 1) {
                best = changed;
                break;
            }
            const int sign = (code >> (2 * (r * cols + c)) & 3) + 1;
            r += (sign == 3) - (sign == 4);
            c += (sign == 1) - (sign == 2);
            if (r < 0 || r >= rows || c < 0 || c >= cols) break;
        }
    }
    return best;
}

int main() {
    const auto solve = [](vector<vector<int>> grid) { return Solution().minCost(grid); };
    CHECK_EQ(solve({{1, 1, 1, 1}, {2, 2, 2, 2}, {1, 1, 1, 1}, {2, 2, 2, 2}}), 3);
    CHECK_EQ(solve({{1, 1, 3}, {3, 2, 2}, {1, 1, 4}}), 0);
    CHECK_EQ(solve({{1, 2}, {4, 3}}), 1);
    CHECK_EQ(solve({{4}}), 0);
    for (int round = 0; round < 150; ++round) {
        const int rows = test::rand_int(1, 3), cols = test::rand_int(1, rows == 3 ? 2 : 3);
        const auto grid = test::rand_grid(rows, cols, 1, 4);
        CHECK_EQ(solve(grid), brute(grid));
    }
    CHECK_EQ(solve(vector<vector<int>>(100, vector<int>(100, 2))), 198);
    const auto large = test::rand_grid(100, 100, 1, 4);
    CHECK_FAST(test::elapsed_ms([&] { solve(large); }), 100);
    return test::finish("1368");
}
