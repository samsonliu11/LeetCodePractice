#include "test_util.h"

#include "../../C++/3519-count-numbers-with-non-decreasing-digits.cpp"

static int solve(string l, string r, int b) {
    return Solution().countNumbers(l, r, b);
}

int main() {
    CHECK_EQ(solve("23", "28", 8), 3);
    CHECK_EQ(solve("2", "7", 2), 2);
    for (int round = 0; round < 1500; ++round) {
        const int r = test::rand_int(1, 1500), l = test::rand_int(1, r), b = test::rand_int(2, 10);
        int expected = 0;
        for (int x = l; x <= r; ++x) {
            bool good = true;
            for (int y = x; y >= b; y /= b) good = good && y / b % b <= y % b;
            expected += good;
        }
        CHECK_EQ(solve(to_string(l), to_string(r), b), expected);
    }
    CHECK_EQ(solve("1", string(100, '9'), 2), 332);
    return test::finish("3519");
}
