#include "test_util.h"

#include "../../C++/3710-maximum-partition-factor.cpp"

static int solve(vector<vector<int>> points) {
    return Solution().maxPartitionFactor(points);
}

int main() {
    CHECK_EQ(solve({{0, 0}, {0, 2}, {2, 0}, {2, 2}}), 4);
    CHECK_EQ(solve({{0, 0}, {0, 1}, {10, 0}}), 11);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(2, 8), span = test::rand_int(1, 12);
        const auto points = test::rand_grid(n, 2, -span, span);
        int best = 0;
        for (int mask = 1; mask + 1 < 1 << n; ++mask) {
            int closest = INT_MAX;
            for (int i = 0; i < n; ++i) {
                for (int j = i + 1; j < n; ++j) {
                    if ((mask >> i & 1) != (mask >> j & 1)) continue;
                    closest = min(closest, abs(points[i][0] - points[j][0]) + abs(points[i][1] - points[j][1]));
                }
            }
            if (n > 2) best = max(best, closest);
        }
        CHECK_EQ(solve(points), best);
    }
    const int far = 100000000;
    CHECK_EQ(solve({{-far, -far}, {far, far}, {far, far}, {-far, -far}}), 2 * 2 * far);
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_grid(500, 2, -far, far)) > 0); }), 300);
    return test::finish("3710");
}
