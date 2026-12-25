#include "test_util.h"

#include "../../C++/2617-minimum-number-of-visited-cells-in-a-grid.cpp"

static int brute(const vector<vector<int>>& grid) {
    const int m = grid.size(), n = grid[0].size();
    vector<vector<int>> best(m, vector<int>(n, INT_MAX));
    best[0][0] = 1;
    for (int r = 0; r < m; ++r) {
        for (int c = 0; c < n; ++c) {
            if (best[r][c] == INT_MAX) continue;
            for (int step = 1; step <= grid[r][c]; ++step) {
                if (c + step < n) best[r][c + step] = min(best[r][c + step], best[r][c] + 1);
                if (r + step < m) best[r + step][c] = min(best[r + step][c], best[r][c] + 1);
            }
        }
    }
    return best[m - 1][n - 1] == INT_MAX ? -1 : best[m - 1][n - 1];
}

static vector<vector<int>> random_board(int m, int n, int reach) {
    auto grid = test::rand_grid(m, n, 0, min(reach, m * n - 1));
    grid[m - 1][n - 1] = 0;
    return grid;
}

int main() {
    const auto solve = [](vector<vector<int>> grid) {
        return Solution().minimumVisitedCells(grid);
    };
    CHECK_EQ(solve({{3, 4, 2, 1}, {4, 2, 3, 1}, {2, 1, 0, 0}, {2, 4, 0, 0}}), 4);
    CHECK_EQ(solve({{3, 4, 2, 1}, {4, 2, 1, 1}, {2, 1, 1, 0}, {3, 4, 1, 0}}), 3);
    CHECK_EQ(solve({{2, 1, 0}, {1, 0, 0}}), -1);
    CHECK_EQ(solve({{0}}), 1);
    for (int round = 0; round < 2000; ++round) {
        const auto grid = random_board(test::rand_int(1, 7), test::rand_int(1, 7), test::rand_int(1, 6));
        CHECK_EQ(solve(grid), brute(grid));
    }
    for (const auto& [m, n] : {pair{1, 100000}, {100000, 1}, {316, 316}}) {
        const auto grid = random_board(m, n, 300);
        CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(grid), brute(grid)); }), 1500);
    }
    return test::finish("2617");
}
