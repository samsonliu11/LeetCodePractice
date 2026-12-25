#include "test_util.h"

#include "../../C++/3725-count-ways-to-choose-coprime-integers-from-rows.cpp"

static int solve(vector<vector<int>> mat) {
    return Solution().countCoprime(mat);
}

int main() {
    CHECK_EQ(solve({{1, 2}, {3, 4}}), 3);
    CHECK_EQ(solve({{2, 2}, {2, 2}}), 0);
    for (int round = 0; round < 500; ++round) {
        const int m = test::rand_int(1, 4), n = test::rand_int(1, 4);
        const auto mat = test::rand_grid(m, n, 1, round % 2 ? 12 : 150);
        int codes = 1, expected = 0;
        for (int i = 0; i < m; ++i) codes *= n;
        for (int code = 0; code < codes; ++code) {
            int common = 0;
            for (int i = 0, rest = code; i < m; ++i, rest /= n) common = gcd(common, mat[i][rest % n]);
            expected += common == 1;
        }
        CHECK_EQ(solve(mat), expected);
    }
    return test::finish("3725");
}
