#include "test_util.h"

#include "../../C++/3272-find-the-count-of-good-integers.cpp"

static long long solve(int n, int k) {
    return Solution().countGoodIntegers(n, k);
}

int main() {
    CHECK_EQ(solve(3, 5), 27LL);
    CHECK_EQ(solve(1, 4), 2LL);
    CHECK_EQ(solve(5, 6), 2468LL);
    for (int n = 1, low = 1; n <= 5; ++n, low *= 10) {
        for (int k = 1; k <= 9; ++k) {
            set<string> digits;
            for (int x = low; x < 10 * low; ++x) {
                string s = to_string(x);
                if (x % k || !equal(s.begin(), s.end(), s.rbegin())) continue;
                sort(s.begin(), s.end());
                digits.insert(s);
            }
            long long expected = 0;
            for (int x = low; x < 10 * low; ++x) {
                string s = to_string(x);
                sort(s.begin(), s.end());
                expected += static_cast<long long>(digits.count(s));
            }
            CHECK_EQ(solve(n, k), expected);
        }
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(10, 1) > 0); }), 200);
    return test::finish("3272");
}
