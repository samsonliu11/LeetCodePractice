#include "test_util.h"
#include "../../C++/0593-valid-square.cpp"

// Tries every cyclic order: equal nonzero sides with right angles at each corner.
static bool brute(vector<vector<int>> p) {
    vector<int> order = {0, 1, 2, 3};
    do {
        bool ok = true;
        long long side = -1;
        for (int i = 0; i < 4 && ok; ++i) {
            const auto& a = p[order[i]];
            const auto& b = p[order[(i + 1) % 4]];
            const auto& c = p[order[(i + 2) % 4]];
            const long long ux = b[0] - a[0], uy = b[1] - a[1];
            const long long vx = c[0] - b[0], vy = c[1] - b[1];
            const long long len = ux * ux + uy * uy;
            if (len == 0 || (side != -1 && len != side) || ux * vx + uy * vy != 0) ok = false;
            side = len;
        }
        if (ok) return true;
    } while (next_permutation(order.begin(), order.end()));
    return false;
}

static bool run(vector<vector<int>> p) {
    return Solution().validSquare(p[0], p[1], p[2], p[3]);
}

int main() {
    CHECK_EQ(run({{0, 0}, {1, 1}, {1, 0}, {0, 1}}), true);
    CHECK_EQ(run({{0, 0}, {1, 1}, {1, 0}, {0, 12}}), false);
    CHECK_EQ(run({{1, 0}, {-1, 0}, {0, 1}, {0, -1}}), true);

    CHECK_EQ(run({{0, 0}, {0, 0}, {0, 0}, {0, 0}}), false);
    CHECK_EQ(run({{0, 0}, {1, 1}, {0, 0}, {1, 1}}), false);
    CHECK_EQ(run({{0, 0}, {2, 0}, {3, 1}, {1, 1}}), false);
    CHECK_EQ(run({{0, 0}, {1, 2}, {3, 1}, {2, -1}}), true);
    CHECK_EQ(run({{-10000, -10000}, {10000, 10000}, {-10000, 10000}, {10000, -10000}}), true);

    for (int iter = 0; iter < 20000; ++iter) {
        vector<vector<int>> p(4, vector<int>(2));
        if (test::rand_int(0, 1)) {
            const int x = test::rand_int(-50, 50), y = test::rand_int(-50, 50);
            const int dx = test::rand_int(-50, 50), dy = test::rand_int(-50, 50);
            p = {{x, y}, {x + dx, y + dy}, {x + dx - dy, y + dy + dx}, {x - dy, y + dx}};
            if (test::rand_int(0, 2) == 0) p[test::rand_int(0, 3)][test::rand_int(0, 1)] += test::rand_int(-1, 1);
            shuffle(p.begin(), p.end(), test::rng());
        } else {
            for (auto& q : p) q = {test::rand_int(-3, 3), test::rand_int(-3, 3)};
        }
        CHECK_EQ(run(p), brute(p));
    }

    int count = 0;
    const double ms = test::elapsed_ms([&] {
        for (int i = 0; i < 200000; ++i) count += run({{0, 0}, {i % 10000, 1}, {i % 10000 - 1, 1 + i % 10000}, {-1, i % 10000}});
    });
    CHECK(count > 0);
    CHECK_FAST(ms, 3000);

    return test::finish("0593");
}
