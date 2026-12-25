#include "test_util.h"

#include "../../C++/2267-check-if-there-is-a-valid-parentheses-string-path.cpp"

static bool brute(const vector<vector<char>>& grid, size_t r, size_t c, int balance) {
    balance += grid[r][c] == '(' ? 1 : -1;
    if (balance < 0) return false;
    if (r + 1 == grid.size() && c + 1 == grid[0].size()) return balance == 0;
    return (r + 1 < grid.size() && brute(grid, r + 1, c, balance)) ||
           (c + 1 < grid[0].size() && brute(grid, r, c + 1, balance));
}

int main() {
    const auto solve = [](vector<vector<char>> grid) { return Solution().hasValidPath(grid); };
    CHECK_EQ(solve({{'(', '(', '('}, {')', '(', ')'}, {'(', '(', ')'}, {'(', '(', ')'}}), true);
    CHECK_EQ(solve({{')', ')'}, {'(', '('}}), false);
    int valid = 0;
    for (int round = 0; round < 4000; ++round) {
        vector<vector<char>> grid(test::rand_int(1, 6), vector<char>(test::rand_int(1, 6)));
        for (auto& row : grid) {
            for (char& cell : row) cell = test::rand_int(0, 1) ? '(' : ')';
        }
        if (round % 2) grid[0][0] = '(';
        const bool expected = brute(grid, 0, 0, 0);
        valid += expected;
        CHECK_EQ(solve(grid), expected);
    }
    CHECK(valid > 100);
    // All paths climb to 100 open brackets on the middle diagonal and close them again.
    vector<vector<char>> grid(100, vector<char>(101, '('));
    for (int r = 0; r < 100; ++r) {
        for (int c = 0; c < 101; ++c) {
            if (r + c >= 100) grid[r][c] = ')';
        }
    }
    for (auto& row : grid) row.resize(100);
    CHECK_FAST(test::elapsed_ms([&] { CHECK(!solve(grid)); }), 20);
    grid.pop_back();
    CHECK_FAST(test::elapsed_ms([&] { CHECK(!solve(grid)); }), 20);
    CHECK(solve(vector<vector<char>>{vector<char>{'(', ')', '(', '(', ')', ')'}}));
    return test::finish("2267");
}
