#include "test_util.h"

#include "../../C++/0780-reaching-points.cpp"

static bool brute(int sx, int sy, int tx, int ty) {
    if (sx > tx || sy > ty) return false;
    if (sx == tx && sy == ty) return true;
    return brute(sx, sx + sy, tx, ty) || brute(sx + sy, sy, tx, ty);
}

int main() {
    const auto solve = [](int sx, int sy, int tx, int ty) {
        return Solution().reachingPoints(sx, sy, tx, ty);
    };
    CHECK_EQ(solve(1, 1, 3, 5), true);
    CHECK_EQ(solve(1, 1, 2, 2), false);
    CHECK_EQ(solve(1, 1, 1, 1), true);
    for (int sx = 1; sx <= 7; ++sx) {
        for (int sy = 1; sy <= 7; ++sy) {
            for (int tx = 1; tx <= 30; ++tx) {
                for (int ty = 1; ty <= 30; ++ty) {
                    CHECK_EQ(solve(sx, sy, tx, ty), brute(sx, sy, tx, ty));
                }
            }
        }
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(1, 1, 1000000000, 1));
        CHECK(solve(1, 1, 999999999, 1000000000));
        CHECK(!solve(2, 2, 999999999, 1000000000));
        // Consecutive Fibonacci numbers retrace the whole sequence.
        CHECK(solve(2, 1, 433494437, 701408733));
        CHECK(!solve(1, 2, 433494437, 701408733));
    }), 5);
    return test::finish("0780");
}
