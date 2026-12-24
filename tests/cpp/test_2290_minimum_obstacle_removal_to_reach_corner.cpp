#include "test_util.h"

#include "../../C++/2290-minimum-obstacle-removal-to-reach-corner.cpp"

// Bellman-Ford relaxation until no distance changes.
static int brute(const vector<vector<int>>& grid) {
    const int rows = grid.size(), cols = grid[0].size();
    vector<vector<int>> cost(rows, vector<int>(cols, 1000));
    cost[0][0] = 0;
    for (bool changed = true; changed;) {
        changed = false;
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                for (auto [y, x] : {pair{r - 1, c}, {r + 1, c}, {r, c - 1}, {r, c + 1}}) {
                    if (y < 0 || y >= rows || x < 0 || x >= cols || cost[y][x] + grid[r][c] >= cost[r][c]) continue;
                    cost[r][c] = cost[y][x] + grid[r][c];
                    changed = true;
                }
    }
    return cost[rows - 1][cols - 1];
}

int main() {
    const auto solve = [](vector<vector<int>> grid) { return Solution().minimumObstacles(grid); };
    CHECK_EQ(solve({{0, 1, 1}, {1, 1, 0}, {1, 1, 0}}), 2);
    CHECK_EQ(solve({{0, 1, 0, 0, 0}, {0, 1, 0, 1, 0}, {0, 0, 0, 1, 0}}), 0);
    CHECK_EQ(solve({{0, 0}}), 0);
    for (int round = 0; round < 2000; ++round) {
        const int rows = test::rand_int(1, 7), cols = test::rand_int(rows == 1 ? 2 : 1, 7);
        auto grid = test::rand_grid(rows, cols, 0, 99);
        const int density = test::rand_int(10, 95);
        for (auto& row : grid)
            for (int& cell : row) cell = cell < density;
        grid[0][0] = grid[rows - 1][cols - 1] = 0;
        CHECK_EQ(solve(grid), brute(grid));
    }
    vector<vector<int>> column(100000, vector<int>(1, 1));
    column.front()[0] = column.back()[0] = 0;
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(column), 99998); }), 200);
    auto square = test::rand_grid(316, 316, 0, 1);
    square[0][0] = square[315][315] = 0;
    CHECK_FAST(test::elapsed_ms([&] { solve(square); }), 200);
    return test::finish("2290");
}
