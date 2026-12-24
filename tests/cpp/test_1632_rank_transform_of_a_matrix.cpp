#include "test_util.h"

#include "../../C++/1632-rank-transform-of-a-matrix.cpp"

// Raises ranks from 1 until every rule holds; the least fixed point is the minimal ranking.
static vector<vector<int>> brute(const vector<vector<int>>& m) {
    const int rows = m.size(), cols = m[0].size();
    vector<vector<int>> rank(rows, vector<int>(cols, 1));
    for (bool changed = true; changed;) {
        changed = false;
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c) {
                int need = rank[r][c];
                const auto compare = [&](int y, int x) {
                    if (m[y][x] < m[r][c]) need = max(need, rank[y][x] + 1);
                    if (m[y][x] == m[r][c]) need = max(need, rank[y][x]);
                };
                for (int y = 0; y < rows; ++y) compare(y, c);
                for (int x = 0; x < cols; ++x) compare(r, x);
                if (need != rank[r][c]) changed = true;
                rank[r][c] = need;
            }
    }
    return rank;
}

int main() {
    const auto solve = [](vector<vector<int>> matrix) { return Solution().matrixRankTransform(matrix); };
    CHECK_EQ(solve({{1, 2}, {3, 4}}), (vector<vector<int>>{{1, 2}, {2, 3}}));
    CHECK_EQ(solve({{7, 7}, {7, 7}}), (vector<vector<int>>{{1, 1}, {1, 1}}));
    CHECK_EQ(solve({{20, -21, 14}, {-19, 4, 19}, {22, -47, 24}, {-19, 4, 19}}),
             (vector<vector<int>>{{4, 2, 3}, {1, 3, 4}, {5, 1, 6}, {1, 3, 4}}));
    for (int round = 0; round < 1500; ++round) {
        const int limit = test::rand_int(0, 8);
        const auto matrix = test::rand_grid(test::rand_int(1, 6), test::rand_int(1, 6), -limit, limit);
        CHECK_EQ(solve(matrix), brute(matrix));
    }
    const auto spread = test::rand_grid(500, 500, -1000000000, 1000000000), tied = test::rand_grid(500, 500, 0, 3);
    CHECK_FAST(test::elapsed_ms([&] {
        solve(spread);
        solve(tied);
    }), 500);
    return test::finish("1632");
}
