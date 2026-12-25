#include "test_util.h"

#include "../../C++/1326-minimum-number-of-taps-to-open-to-water-a-garden.cpp"

static int solve(int n, vector<int> ranges) {
    return Solution().minTaps(n, ranges);
}

int main() {
    CHECK_EQ(solve(5, {3, 4, 1, 1, 0, 0}), 1);
    CHECK_EQ(solve(3, {0, 0, 0, 0}), -1);
    for (int round = 0; round < 1000; ++round) {
        const int n = test::rand_int(1, 9);
        const auto ranges = test::rand_ints(n + 1, 0, 3);
        int best = -1;
        for (int mask = 0; mask < 1 << (n + 1); ++mask) {
            int cells = 0;
            for (int i = 0; i <= n; ++i) {
                for (int x = max(0, i - ranges[i]); mask >> i & 1 && x < min(n, i + ranges[i]); ++x) cells |= 1 << x;
            }
            const int size = __builtin_popcount(static_cast<unsigned>(mask));
            if (cells == (1 << n) - 1 && (best < 0 || size < best)) best = size;
        }
        CHECK_EQ(solve(n, ranges), best);
    }
    return test::finish("1326");
}
