#include "test_util.h"

#include "../../C++/3352-count-k-reducible-numbers-less-than-n.cpp"

static int solve(string s, int k) {
    return Solution().countKReducibleNumbers(s, k);
}

int main() {
    CHECK_EQ(solve("111", 1), 3);
    CHECK_EQ(solve("1000", 2), 6);
    CHECK_EQ(solve("1", 3), 0);
    for (int n = 1; n < 700; ++n) {
        string s;
        for (int x = n; x; x /= 2) s.insert(s.begin(), static_cast<char>('0' + x % 2));
        for (int k = 1; k <= 5; ++k) {
            int expected = 0;
            for (int x = 1; x < n; ++x) {
                int y = x, steps = 0;
                while (y > 1) y = __builtin_popcount(static_cast<unsigned>(y)), ++steps;
                expected += steps <= k;
            }
            CHECK_EQ(solve(s, k), expected);
        }
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(string(800, '1'), 5) > 0); }), 50);
    return test::finish("3352");
}
