#include "test_util.h"

#include "../../C++/4086-minimum-interval-selection-to-cover-target-intervals.cpp"

static int solve(vector<vector<int>> availableIntervals, vector<vector<int>> targetIntervals) {
    return Solution().minSelection(availableIntervals, targetIntervals);
}

int main() {
    CHECK_EQ(solve({{1, 4}, {1, 7}, {3, 9}, {5, 10}, {10, 15}}, {{1, 3}, {2, 5}, {7, 8}, {10, 13}, {11, 15}, {12, 13}}), 3);
    CHECK_EQ(solve({{4, 6}, {1, 4}, {2, 5}}, {{3, 4}, {2, 5}, {6, 7}}), -1);
    CHECK_EQ(solve({{1, 2}, {3, 4}}, {{1, 4}}), -1);
    int possible = 0;
    for (int round = 0; round < 3000; ++round) {
        const auto make = [](int size, int span) {
            vector<vector<int>> list(size);
            for (auto& x : list) {
                const int a = test::rand_int(1, 9);
                x = {a, min(9, a + test::rand_int(0, span))};
            }
            return list;
        };
        const auto offers = make(test::rand_int(1, 8), 5), targets = make(test::rand_int(1, 3), 4);
        // Integer points and midpoints decide coverage: scale by two.
        int need = 0;
        for (const auto& t : targets) {
            for (int x = 2 * t[0]; x <= 2 * t[1]; ++x) need |= 1 << x;
        }
        int best = -1;
        for (int mask = 0; mask < 1 << offers.size(); ++mask) {
            int have = 0;
            for (size_t i = 0; i < offers.size(); ++i) {
                for (int x = 2 * offers[i][0]; mask >> i & 1 && x <= 2 * offers[i][1]; ++x) have |= 1 << x;
            }
            const int size = __builtin_popcount(static_cast<unsigned>(mask));
            if ((need & ~have) == 0 && (best < 0 || size < best)) best = size;
        }
        possible += best > 0;
        CHECK_EQ(solve(offers, targets), best);
    }
    CHECK(possible > 500);
    return test::finish("4086");
}
