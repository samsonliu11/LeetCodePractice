#include "test_util.h"

#include "../../C++/2132-stamping-the-grid.cpp"

static bool brute(const vector<vector<int>>& grid, int height, int width) {
    const int m = static_cast<int>(grid.size()), n = static_cast<int>(grid[0].size());
    auto stamped = grid;
    for (int r = 0; r + height <= m; ++r) {
        for (int c = 0; c + width <= n; ++c) {
            bool fits = true;
            for (int i = r; i < r + height; ++i) {
                for (int j = c; j < c + width; ++j) fits = fits && grid[i][j] == 0;
            }
            for (int i = r; fits && i < r + height; ++i) {
                for (int j = c; j < c + width; ++j) stamped[i][j] = 1;
            }
        }
    }
    for (const auto& row : stamped) {
        for (int cell : row) {
            if (cell == 0) return false;
        }
    }
    return true;
}

int main() {
    const auto solve = [](vector<vector<int>> grid, int stampHeight, int stampWidth) {
        return Solution().possibleToStamp(grid, stampHeight, stampWidth);
    };
    CHECK_EQ(solve({{1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}}, 4, 3),
             true);
    CHECK_EQ(solve({{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}, 2, 2), false);
    int possible = 0;
    for (int round = 0; round < 4000; ++round) {
        vector<vector<int>> grid(test::rand_int(1, 7), vector<int>(test::rand_int(1, 7)));
        const int sparsity = test::rand_int(1, 12);
        for (auto& row : grid) {
            for (int& cell : row) cell = test::rand_int(0, sparsity) == 0;
        }
        const int height = test::rand_int(1, 3), width = test::rand_int(1, 3);
        const bool expected = brute(grid, height, width);
        possible += expected;
        CHECK_EQ(solve(grid, height, width), expected);
    }
    CHECK(possible > 100 && possible < 3900);
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(vector<vector<int>>(400, vector<int>(500)), 200, 300));
        CHECK(solve(vector<vector<int>>(1, vector<int>(100000)), 1, 100000));
        CHECK(!solve(vector<vector<int>>(100000, vector<int>(1)), 1, 2));
        CHECK(!solve(vector<vector<int>>(2, vector<int>(100000)), 100000, 100000));
    }), 300);
    return test::finish("2132");
}
