#include "test_util.h"

#include "../../C++/1453-maximum-number-of-darts-inside-of-a-circular-dartboard.cpp"

// Independent check with explicit long double centers and a small tolerance.
static int brute(const vector<vector<int>>& d, int r) {
    int best = 1;
    for (size_t i = 0; i < d.size(); ++i)
        for (size_t j = 0; j < d.size(); ++j) {
            const long double dx = d[j][0] - d[i][0], dy = d[j][1] - d[i][1], length = sqrtl(dx * dx + dy * dy);
            if (i == j || length > 2.0L * r) continue;
            const long double height = sqrtl(max(0.0L, r * static_cast<long double>(r) - length * length / 4));
            const long double cx = d[i][0] + dx / 2 - dy / length * height, cy = d[i][1] + dy / 2 + dx / length * height;
            int inside = 0;
            for (const auto& p : d) inside += hypotl(p[0] - cx, p[1] - cy) <= r + 1e-9L;
            best = max(best, inside);
        }
    return best;
}

static vector<vector<int>> random_points(int count, int limit) {
    set<vector<int>> unique;
    while (static_cast<int>(unique.size()) < count) unique.insert(test::rand_ints(2, -limit, limit));
    return {unique.begin(), unique.end()};
}

int main() {
    const auto solve = [](vector<vector<int>> darts, int r) { return Solution().numPoints(darts, r); };
    CHECK_EQ(solve({{-2, 0}, {2, 0}, {0, 2}, {0, -2}}, 2), 4);
    CHECK_EQ(solve({{-3, 0}, {3, 0}, {2, 6}, {5, 4}, {0, 9}, {7, 8}}, 5), 5);
    CHECK_EQ(solve({{10000, -10000}}, 1), 1);
    // Twelve lattice points lie exactly on a radius-5000 circle, so none may be lost to rounding.
    const vector<vector<int>> rim{{5000, 0}, {-5000, 0}, {0, 5000}, {0, -5000}, {3000, 4000}, {-3000, 4000},
                                  {3000, -4000}, {-3000, -4000}, {4000, 3000}, {-4000, 3000}, {4000, -3000}, {-4000, -3000}};
    CHECK_EQ(solve(rim, 5000), 12);
    for (int round = 0; round < 2000; ++round) {
        const int limit = test::rand_int(2, 12);
        const auto darts = random_points(test::rand_int(1, 12), limit);
        const int r = test::rand_int(1, limit);
        CHECK_EQ(solve(darts, r), brute(darts, r));
    }
    for (int round = 0; round < 20; ++round) {
        const auto darts = random_points(60, 6000);
        CHECK_EQ(solve(darts, 5000), brute(darts, 5000));
    }
    const auto large = random_points(100, 3000);
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(large, 5000), 100); }), 100);
    return test::finish("1453");
}
