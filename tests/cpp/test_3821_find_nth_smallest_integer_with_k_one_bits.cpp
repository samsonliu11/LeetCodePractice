#include "test_util.h"

#include "../../C++/3821-find-nth-smallest-integer-with-k-one-bits.cpp"

static long long solve(long long n, int k) {
    return Solution().nthSmallest(n, k);
}

int main() {
    CHECK_EQ(solve(4LL, 2), 9LL);
    CHECK_EQ(solve(3LL, 1), 4LL);
    for (int k = 1; k <= 12; ++k) {
        long long n = 0;
        for (int x = 1; x < 5000; ++x) {
            if (__builtin_popcount(static_cast<unsigned>(x)) == k) CHECK_EQ(solve(++n, k), static_cast<long long>(x));
        }
    }
    CHECK_EQ(solve(1, 50), (1LL << 50) - 1);
    CHECK_EQ(solve(50, 1), 1LL << 49);
    CHECK_EQ(solve(126410606437752LL, 25), ((1LL << 25) - 1) << 25);
    return test::finish("3821");
}
