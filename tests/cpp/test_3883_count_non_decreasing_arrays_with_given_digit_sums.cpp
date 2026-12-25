#include "test_util.h"

#include "../../C++/3883-count-non-decreasing-arrays-with-given-digit-sums.cpp"

static int solve(vector<int> digitSum) {
    return Solution().countArrays(digitSum);
}

int main() {
    CHECK_EQ(solve({25, 1}), 6);
    CHECK_EQ(solve({1}), 4);
    CHECK_EQ(solve({2, 49, 23}), 0);
    const auto digits = [](int x) {
        int sum = 0;
        for (; x; x /= 10) sum += x % 10;
        return sum;
    };
    for (int round = 0; round < 30; ++round) {
        const auto wanted = test::rand_ints(test::rand_int(1, 2), round % 2 ? 0 : 20, 32);
        long long expected = 0;
        for (int a = 0; a <= 5000; ++a) {
            if (digits(a) != wanted[0]) continue;
            if (wanted.size() == 1) ++expected;
            for (int b = a; wanted.size() == 2 && b <= 5000; ++b) expected += digits(b) == wanted[1];
        }
        CHECK_EQ(solve(wanted), static_cast<int>(expected % 1000000007));
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(vector<int>(1000, 15)) >= 0); }), 80);
    return test::finish("3883");
}
