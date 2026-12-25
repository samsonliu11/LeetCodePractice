#include "test_util.h"

#include "../../C++/3317-find-the-number-of-possible-ways-for-an-event.cpp"

static int solve(int n, int x, int y) {
    return Solution().numberOfWays(n, x, y);
}

int main() {
    CHECK_EQ(solve(1, 2, 3), 6);
    CHECK_EQ(solve(5, 2, 1), 32);
    CHECK_EQ(solve(3, 3, 4), 684);
    for (int n = 1; n <= 5; ++n) {
        for (int x = 1; x <= 4; ++x) {
            for (int y = 1; y <= 3; ++y) {
                int codes = 1, expected = 0;
                for (int i = 0; i < n; ++i) codes *= x;
                for (int code = 0; code < codes; ++code) {
                    set<int> used;
                    for (int i = 0, rest = code; i < n; ++i, rest /= x) used.insert(rest % x);
                    int scores = 1;
                    for (size_t i = 0; i < used.size(); ++i) scores *= y;
                    expected += scores;
                }
                CHECK_EQ(solve(n, x, y), expected);
            }
        }
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(1000, 1000, 1000) > 0); }), 60);
    return test::finish("3317");
}
