#include "test_util.h"
#include "../../C++/0464-can-i-win.cpp"

// Plain minimax with no memoization.
static bool brute(int m, int used, int remaining) {
    for (int x = 1; x <= m; ++x) {
        if (used >> x & 1) continue;
        if (x >= remaining || !brute(m, used | 1 << x, remaining - x)) return true;
    }
    return false;
}

static bool brute_root(int m, int total) {
    if (total <= 0) return true;
    if (m * (m + 1) / 2 < total) return false;
    return brute(m, 0, total);
}

int main() {
    CHECK_EQ(Solution().canIWin(10, 11), false);
    CHECK_EQ(Solution().canIWin(10, 0), true);
    CHECK_EQ(Solution().canIWin(10, 1), true);

    CHECK_EQ(Solution().canIWin(1, 1), true);
    CHECK_EQ(Solution().canIWin(1, 2), false);
    CHECK_EQ(Solution().canIWin(20, 300), false);
    CHECK_EQ(Solution().canIWin(20, 210), false);
    CHECK_EQ(Solution().canIWin(5, 15), true);
    CHECK_EQ(Solution().canIWin(4, 6), true);

    for (int m = 1; m <= 8; ++m)
        for (int total = 0; total <= m * (m + 1) / 2 + 2; ++total)
            CHECK_EQ(Solution().canIWin(m, total), brute_root(m, total));

    int wins = 0;
    const double ms = test::elapsed_ms([&] {
        for (int total = 150; total <= 210; total += 10) wins += Solution().canIWin(20, total);
    });
    CHECK(wins >= 0);
    CHECK_FAST(ms, 10000);

    return test::finish("0464");
}
