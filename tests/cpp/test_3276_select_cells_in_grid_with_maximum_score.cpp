#include "test_util.h"

#include "../../C++/3276-select-cells-in-grid-with-maximum-score.cpp"

static int solve(vector<vector<int>> grid) {
    return Solution().maxScore(grid);
}

static int pick(const vector<vector<int>>& grid, size_t r, set<int>& used) {
    if (r == grid.size()) return 0;
    int best = pick(grid, r + 1, used);
    for (int x : grid[r]) {
        if (!used.insert(x).second) continue;
        best = max(best, x + pick(grid, r + 1, used));
        used.erase(x);
    }
    return best;
}

int main() {
    CHECK_EQ(solve({{1, 2, 3}, {4, 3, 2}, {1, 1, 1}}), 8);
    CHECK_EQ(solve({{8, 7, 6}, {8, 3, 2}}), 15);
    for (int round = 0; round < 500; ++round) {
        const auto grid = test::rand_grid(test::rand_int(1, 5), test::rand_int(1, 4), 1, round % 2 ? 8 : 100);
        set<int> used;
        CHECK_EQ(solve(grid), pick(grid, 0, used));
    }
    CHECK(solve(test::rand_grid(10, 10, 1, 100)) > 0);
    return test::finish("3276");
}
