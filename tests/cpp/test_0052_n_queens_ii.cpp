#include "test_util.h"

#include "../../C++/0052-n-queens-ii.cpp"

static int brute(int n) {
    vector<int> column(n);
    iota(column.begin(), column.end(), 0);
    int count = 0;
    do {
        bool peaceful = true;
        for (int a = 0; a < n; ++a) {
            for (int b = a + 1; b < n; ++b) peaceful = peaceful && abs(column[a] - column[b]) != b - a;
        }
        count += peaceful;
    } while (next_permutation(column.begin(), column.end()));
    return count;
}

int main() {
    const auto solve = [](int n) { return Solution().totalNQueens(n); };
    CHECK_EQ(solve(4), 2);
    CHECK_EQ(solve(1), 1);
    for (int n = 1; n <= 8; ++n) CHECK_EQ(solve(n), brute(n));
    CHECK_EQ(solve(9), 352);
    return test::finish("0052");
}
