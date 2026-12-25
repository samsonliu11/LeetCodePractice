#include "test_util.h"

#include "../../C++/2258-escape-the-spreading-fire.cpp"

static bool survives(vector<vector<int>> grid, int wait) {
    const int m = grid.size(), n = grid[0].size();
    vector<vector<int>> here(m, vector<int>(n));
    here[0][0] = 1;
    const auto spread = [&](const vector<vector<int>>& from, int value) {
        auto next = from;
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (from[r][c] != value) continue;
                if (r > 0) next[r - 1][c] = value;
                if (c > 0) next[r][c - 1] = value;
                if (r + 1 < m) next[r + 1][c] = value;
                if (c + 1 < n) next[r][c + 1] = value;
            }
        }
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 2) next[r][c] = value == 1 && from[r][c] != 1 ? from[r][c] : 0;
            }
        }
        return next;
    };
    for (int t = 0; t <= wait + m * n; ++t) {
        if (t >= wait) {
            here = spread(here, 1);
            for (int r = 0; r < m; ++r) {
                for (int c = 0; c < n; ++c) here[r][c] = here[r][c] == 1 && grid[r][c] == 0;
            }
            if (here[m - 1][n - 1]) return true;
        }
        grid = spread(grid, 1);
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) here[r][c] = here[r][c] && grid[r][c] == 0;
        }
    }
    return false;
}

static int brute(const vector<vector<int>>& grid) {
    const int far = 2 * static_cast<int>(grid.size() * grid[0].size());
    if (survives(grid, far)) return 1000000000;
    for (int wait = far; wait >= 0; --wait) {
        if (survives(grid, wait)) return wait;
    }
    return -1;
}

int main() {
    const auto solve = [](vector<vector<int>> grid) { return Solution().maximumMinutes(grid); };
    CHECK_EQ(solve({{0, 2, 0, 0, 0, 0, 0}, {0, 0, 0, 2, 2, 1, 0}, {0, 2, 0, 0, 1, 2, 0}, {0, 0, 2, 2, 2, 0, 2}, {0, 0, 0, 0, 0, 0, 0}}),
             3);
    CHECK_EQ(solve({{0, 0, 0, 0}, {0, 1, 2, 0}, {0, 2, 0, 0}}), -1);
    CHECK_EQ(solve({{0, 0, 0}, {2, 2, 0}, {1, 2, 0}}), 1000000000);
    for (int round = 0; round < 1200; ++round) {
        const int m = test::rand_int(2, 5), n = test::rand_int(2, 5);
        auto grid = test::rand_grid(m, n, 0, 9);
        const int flames = test::rand_int(0, 2), walls = test::rand_int(0, 4);
        for (auto& row : grid) {
            for (int& cell : row) cell = cell < flames ? 1 : cell < flames + walls ? 2 : 0;
        }
        grid[0][0] = grid[m - 1][n - 1] = 0;
        CHECK_EQ(solve(grid), brute(grid));
    }
    vector<vector<int>> wide(100, vector<int>(200));
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(wide), 1000000000);
        wide[0][199] = 1;
        CHECK_EQ(solve(wide), -1);
    }), 100);
    return test::finish("2258");
}
