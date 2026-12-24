#include "test_util.h"

#include "../../C++/0741-cherry-pickup.cpp"

// Enumerates every outbound path, removes its cherries, then enumerates every second path.
static int brute(vector<vector<int>> grid) {
    const int n = grid.size();
    int best = 0;
    const function<void(int, int, int, bool)> walk = [&](int r, int c, int got, bool second) {
        if (r == n || c == n || grid[r][c] < 0) return;
        const int cell = exchange(grid[r][c], 0);
        if (r == n - 1 && c == n - 1) {
            if (second) best = max(best, got + cell);
            else walk(0, 0, got + cell, true);
        } else {
            walk(r + 1, c, got + cell, second);
            walk(r, c + 1, got + cell, second);
        }
        grid[r][c] = cell;
    };
    walk(0, 0, 0, false);
    return best;
}

int main() {
    const auto solve = [](vector<vector<int>> grid) { return Solution().cherryPickup(grid); };
    CHECK_EQ(solve({{0, 1, -1}, {1, 0, -1}, {1, 1, 1}}), 5);
    CHECK_EQ(solve({{1, 1, -1}, {1, -1, 1}, {-1, 1, 1}}), 0);
    CHECK_EQ(solve({{1}}), 1);
    CHECK_EQ(solve({{0}}), 0);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 5);
        auto grid = test::rand_grid(n, n, 0, 9);
        const int thorns = test::rand_int(0, 3);
        for (auto& row : grid)
            for (int& cell : row) cell = cell < thorns ? -1 : cell % 2;
        grid[0][0] = abs(grid[0][0]);
        grid[n - 1][n - 1] = abs(grid[n - 1][n - 1]);
        CHECK_EQ(solve(grid), brute(grid));
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(vector<vector<int>>(50, vector<int>(50, 1))), 196); }), 50);
    return test::finish("0741");
}
