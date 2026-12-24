#include "test_util.h"

#include "../../C++/0051-n-queens.cpp"

int main() {
    const auto solve = [](int n) {
        auto boards = Solution().solveNQueens(n);
        sort(boards.begin(), boards.end());
        return boards;
    };
    CHECK_EQ(solve(4), (vector<vector<string>>{{"..Q.", "Q...", "...Q", ".Q.."}, {".Q..", "...Q", "Q...", "..Q."}}));
    CHECK_EQ(solve(1), (vector<vector<string>>{{"Q"}}));
    // Permutations already satisfy rows and columns, so only diagonals need checking.
    for (int n = 1; n <= 8; ++n) {
        vector<int> column(n);
        iota(column.begin(), column.end(), 0);
        vector<vector<string>> expected;
        do {
            bool ok = true;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < i; ++j) ok = ok && abs(column[i] - column[j]) != i - j;
            if (!ok) continue;
            vector<string> board(n, string(n, '.'));
            for (int i = 0; i < n; ++i) board[i][column[i]] = 'Q';
            expected.push_back(board);
        } while (next_permutation(column.begin(), column.end()));
        sort(expected.begin(), expected.end());
        CHECK_EQ(solve(n), expected);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(9).size(), size_t{352}); }), 50);
    return test::finish("0051");
}
