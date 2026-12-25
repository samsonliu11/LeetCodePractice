#include "test_util.h"

#include "../../C++/2147-number-of-ways-to-divide-a-long-corridor.cpp"

static int solve(string corridor) {
    return Solution().numberOfWays(corridor);
}

int main() {
    CHECK_EQ(solve("SSPPSPS"), 3);
    CHECK_EQ(solve("PPSPSP"), 1);
    CHECK_EQ(solve("S"), 0);
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(1, 10);
        const string s = test::rand_string(n, "SSP");
        int expected = 0;
        for (int mask = 0; mask < 1 << (n - 1); ++mask) {
            bool good = true;
            for (int i = 0, seats = 0; i < n; ++i) {
                seats += s[i] == 'S';
                if (i < n - 1 && !(mask >> i & 1)) continue;
                good = good && seats == 2;
                seats = 0;
            }
            expected += good;
        }
        CHECK_EQ(solve(s), expected);
    }
    return test::finish("2147");
}
