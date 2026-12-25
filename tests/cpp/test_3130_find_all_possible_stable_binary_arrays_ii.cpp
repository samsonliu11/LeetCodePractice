#include "test_util.h"

#include "../../C++/3130-find-all-possible-stable-binary-arrays-ii.cpp"

static int solve(int zero, int one, int limit) {
    return Solution().numberOfStableArrays(zero, one, limit);
}

int main() {
    CHECK_EQ(solve(1, 1, 2), 2);
    CHECK_EQ(solve(1, 2, 1), 1);
    CHECK_EQ(solve(3, 3, 2), 14);
    for (int zero = 1; zero <= 6; ++zero) {
        for (int one = 1; one <= 6; ++one) {
            for (int limit = 1; limit <= 7; ++limit) {
                int expected = 0;
                const int n = zero + one;
                for (int mask = 0; mask < 1 << n; ++mask) {
                    if (__builtin_popcount(static_cast<unsigned>(mask)) != one) continue;
                    int run = 0, longest = 0;
                    for (int i = 0; i < n; ++i) {
                        run = i && (mask >> i & 1) == (mask >> (i - 1) & 1) ? run + 1 : 1;
                        longest = max(longest, run);
                    }
                    expected += longest <= limit;
                }
                CHECK_EQ(solve(zero, one, limit), expected);
            }
        }
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(1000, 1000, 1), 2); }), 60);
    return test::finish("3130");
}
