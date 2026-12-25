#include "test_util.h"

#include "../../C++/0483-smallest-good-base.cpp"

static long long brute(long long value) {
    for (long long base = 2;; ++base) {
        long long rest = value;
        while (rest % base == 1) rest /= base;
        if (rest == 0) return base;
    }
}

int main() {
    const auto solve = [](string n) { return Solution().smallestGoodBase(n); };
    CHECK_EQ(solve("13"), string("3"));
    CHECK_EQ(solve("4681"), string("8"));
    CHECK_EQ(solve("1000000000000000000"), string("999999999999999999"));
    for (int value = 3; value <= 5000; ++value) CHECK_EQ(solve(to_string(value)), to_string(brute(value)));
    CHECK_EQ(solve("1000000000000000000"), string("999999999999999999"));
    // Repunits built from known bases, including the largest cubic and quadratic cases.
    for (long long base : {2LL, 3LL, 10LL, 999LL, 31622LL, 999999LL, 999999999LL}) {
        long long repunit = base + 1;
        while (repunit <= (1000000000000000000LL - 1) / base) {
            repunit = repunit * base + 1;
            const long long found = stoll(solve(to_string(repunit)));
            long long rest = repunit;
            while (rest % found == 1) rest /= found;
            CHECK(rest == 0 && found <= base);
        }
    }
    return test::finish("0483");
}
