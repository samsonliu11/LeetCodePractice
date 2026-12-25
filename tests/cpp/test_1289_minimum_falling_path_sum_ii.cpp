#include "test_util.h"

#include "../../C++/1289-minimum-falling-path-sum-ii.cpp"

static int brute(const vector<vector<int>>& grid, size_t row, int banned) {
    if (row == grid.size()) return 0;
    int best = INT_MAX;
    for (int c = 0; c < static_cast<int>(grid.size()); ++c) {
        if (c != banned) best = min(best, grid[row][c] + brute(grid, row + 1, c));
    }
    return best;
}

int main() {
    const auto solve = [](vector<vector<int>> grid) { return Solution().minFallingPathSum(grid); };
    CHECK_EQ(solve({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}), 13);
    CHECK_EQ(solve({{7}}), 7);
    for (int round = 0; round < 1000; ++round) {
        const int n = test::rand_int(1, 5);
        const auto grid = test::rand_grid(n, n, -9, 9);
        CHECK_EQ(solve(grid), brute(grid, 0, -1));
    }
    CHECK_EQ(solve(vector<vector<int>>(200, vector<int>(200, -99))), -19800);
    return test::finish("1289");
}
