#include "test_util.h"

#include "../../C++/3405-count-the-number-of-arrays-with-k-matching-adjacent-elements.cpp"

static int solve(int n, int m, int k) {
    return Solution().countGoodArrays(n, m, k);
}

int main() {
    CHECK_EQ(solve(3, 2, 1), 4);
    CHECK_EQ(solve(4, 2, 2), 6);
    CHECK_EQ(solve(5, 2, 0), 2);
    for (int n = 1; n <= 6; ++n) {
        for (int m = 1; m <= 4; ++m) {
            vector<int> expected(n);
            int codes = 1;
            for (int i = 0; i < n; ++i) codes *= m;
            for (int code = 0; code < codes; ++code) {
                int same = 0;
                for (int i = 1, rest = code; i < n; ++i, rest /= m) same += rest % m == rest / m % m;
                ++expected[same];
            }
            for (int k = 0; k < n; ++k) CHECK_EQ(solve(n, m, k), expected[k]);
        }
    }
    return test::finish("3405");
}
