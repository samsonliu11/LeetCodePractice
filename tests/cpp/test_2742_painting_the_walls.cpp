#include "test_util.h"

#include "../../C++/2742-painting-the-walls.cpp"

static int solve(vector<int> cost, vector<int> time) {
    return Solution().paintWalls(cost, time);
}

int main() {
    CHECK_EQ(solve({1, 2, 3, 2}, {1, 2, 3, 2}), 3);
    CHECK_EQ(solve({2, 3, 4, 2}, {1, 1, 1, 1}), 4);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 9);
        const auto cost = test::rand_ints(n, 1, 20), time = test::rand_ints(n, 1, 4);
        int best = INT_MAX;
        for (int mask = 0; mask < 1 << n; ++mask) {
            int total = 0, busy = 0;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) total += cost[i], busy += time[i];
            }
            if (busy >= n - __builtin_popcount(static_cast<unsigned>(mask))) best = min(best, total);
        }
        CHECK_EQ(solve(cost, time), best);
    }
    CHECK_EQ(solve(vector<int>(500, 1000000), vector<int>(500, 1)), 250000000);
    return test::finish("2742");
}
