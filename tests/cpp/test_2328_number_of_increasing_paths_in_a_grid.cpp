#include "test_util.h"

#include "../../C++/2328-number-of-increasing-paths-in-a-grid.cpp"

static int solve(vector<vector<int>> grid) {
    return Solution().countPaths(grid);
}

static int walk(const vector<vector<int>>& g, int r, int c) {
    int total = 1;
    const int m = static_cast<int>(g.size()), n = static_cast<int>(g[0].size());
    if (r && g[r - 1][c] > g[r][c]) total += walk(g, r - 1, c);
    if (r + 1 < m && g[r + 1][c] > g[r][c]) total += walk(g, r + 1, c);
    if (c && g[r][c - 1] > g[r][c]) total += walk(g, r, c - 1);
    if (c + 1 < n && g[r][c + 1] > g[r][c]) total += walk(g, r, c + 1);
    return total;
}

int main() {
    CHECK_EQ(solve({{1, 1}, {3, 4}}), 8);
    CHECK_EQ(solve({{1}, {2}}), 3);
    for (int round = 0; round < 800; ++round) {
        const int m = test::rand_int(1, 5), n = test::rand_int(1, 5);
        const auto grid = test::rand_grid(m, n, 1, round % 2 ? 5 : 30);
        int expected = 0;
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) expected += walk(grid, r, c);
        }
        CHECK_EQ(solve(grid), expected);
    }
    vector<vector<int>> line(1, vector<int>(1000));
    iota(line[0].begin(), line[0].end(), 1);
    CHECK_EQ(solve(line), 500500);
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_grid(1000, 100, 1, 100000)) > 0); }), 200);
    return test::finish("2328");
}
