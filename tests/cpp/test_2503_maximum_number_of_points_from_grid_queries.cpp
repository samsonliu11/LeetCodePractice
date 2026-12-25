#include "test_util.h"

#include "../../C++/2503-maximum-number-of-points-from-grid-queries.cpp"

static vector<int> solve(vector<vector<int>> grid, vector<int> queries) {
    return Solution().maxPoints(grid, queries);
}

int main() {
    CHECK_EQ(solve({{1, 2, 3}, {2, 5, 7}, {3, 5, 1}}, {5, 6, 2}), (vector<int>{5, 8, 1}));
    CHECK_EQ(solve({{5, 2, 1}, {1, 1, 2}}, {3}), (vector<int>{0}));
    for (int round = 0; round < 600; ++round) {
        const int m = test::rand_int(2, 6), n = test::rand_int(2, 6);
        const auto grid = test::rand_grid(m, n, 1, 9);
        const auto queries = test::rand_ints(5, 1, 11);
        vector<int> expected;
        for (int q : queries) {
            set<pair<int, int>> seen;
            vector<pair<int, int>> todo{{0, 0}};
            while (!todo.empty()) {
                const auto [r, c] = todo.back();
                todo.pop_back();
                if (r < 0 || c < 0 || r == m || c == n || grid[r][c] >= q || !seen.insert({r, c}).second) continue;
                todo.insert(todo.end(), {{r + 1, c}, {r - 1, c}, {r, c + 1}, {r, c - 1}});
            }
            expected.push_back(static_cast<int>(seen.size()));
        }
        CHECK_EQ(solve(grid, queries), expected);
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(test::rand_grid(1000, 100, 1, 1000000), test::rand_ints(10000, 1, 1000000)).size() == 10000);
    }), 250);
    return test::finish("2503");
}
