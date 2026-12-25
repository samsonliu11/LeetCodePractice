#include "test_util.h"

#include "../../C++/1931-painting-a-grid-with-three-different-colors.cpp"

static int solve(int m, int n) {
    return Solution().colorTheGrid(m, n);
}

int main() {
    CHECK_EQ(solve(1, 1), 3);
    CHECK_EQ(solve(1, 2), 6);
    CHECK_EQ(solve(5, 5), 580986);
    for (int m = 1; m <= 5; ++m) {
        for (int n = 1; m * n <= 12; ++n) {
            int codes = 1, expected = 0;
            for (int i = 0; i < m * n; ++i) codes *= 3;
            for (int code = 0; code < codes; ++code) {
                int color[12];
                for (int i = 0, rest = code; i < m * n; ++i, rest /= 3) color[i] = rest % 3;
                bool good = true;
                for (int i = 0; i < m * n && good; ++i) {
                    if (i % n && color[i] == color[i - 1]) good = false;
                    if (i >= n && color[i] == color[i - n]) good = false;
                }
                expected += good;
            }
            CHECK_EQ(solve(m, n), expected);
        }
    }
    return test::finish("1931");
}
