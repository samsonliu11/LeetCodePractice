#include "test_util.h"

#include "../../C++/3464-maximize-the-distance-between-points-on-a-square.cpp"

static int solve(int side, vector<vector<int>> points, int k) {
    return Solution().maxDistance(side, points, k);
}

int main() {
    CHECK_EQ(solve(2, {{0, 2}, {2, 0}, {2, 2}, {0, 0}}, 4), 2);
    CHECK_EQ(solve(2, {{0, 0}, {1, 2}, {2, 0}, {2, 2}, {2, 1}}, 4), 1);
    CHECK_EQ(solve(2, {{0, 0}, {0, 1}, {0, 2}, {1, 2}, {2, 0}, {2, 2}, {2, 1}}, 5), 1);
    for (int round = 0; round < 500; ++round) {
        const int side = test::rand_int(2, 6);
        set<vector<int>> chosen;
        for (int i = test::rand_int(4, 11); i > 0 || chosen.size() < 4; --i) {
            const int t = test::rand_int(0, side), edge = test::rand_int(0, 3);
            chosen.insert(edge == 0 ? vector<int>{t, 0} : edge == 1 ? vector<int>{t, side} : edge == 2 ? vector<int>{0, t} : vector<int>{side, t});
        }
        const vector<vector<int>> p(chosen.begin(), chosen.end());
        const int n = static_cast<int>(p.size()), k = test::rand_int(4, min(n, 7));
        int expected = 0;
        for (int mask = 0; mask < 1 << n; ++mask) {
            if (__builtin_popcount(static_cast<unsigned>(mask)) != k) continue;
            int least = INT_MAX;
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < i; ++j) {
                    if (mask >> i & mask >> j & 1) least = min(least, abs(p[i][0] - p[j][0]) + abs(p[i][1] - p[j][1]));
                }
            }
            expected = max(expected, least);
        }
        CHECK_EQ(solve(side, p, k), expected);
    }
    vector<vector<int>> many;
    for (int i = 0; i < 15000; ++i) many.push_back({0, 60000 * i + test::rand_int(0, 50000)});
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(1000000000, many, 25) > 0); }), 1200);
    return test::finish("3464");
}
