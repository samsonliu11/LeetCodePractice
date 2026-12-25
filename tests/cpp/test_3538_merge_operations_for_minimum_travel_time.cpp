#include "test_util.h"

#include "../../C++/3538-merge-operations-for-minimum-travel-time.cpp"

static int solve(int l, int n, int k, vector<int> position, vector<int> time) {
    return Solution().minTravelTime(l, n, k, position, time);
}

int main() {
    CHECK_EQ(solve(10, 4, 1, {0, 3, 8, 10}, {5, 8, 3, 6}), 62);
    CHECK_EQ(solve(5, 5, 1, {0, 1, 2, 3, 5}, {8, 3, 9, 3, 3}), 34);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(2, 8), k = test::rand_int(0, n - 2);
        vector<int> position(n);
        for (int i = 1; i < n; ++i) position[i] = position[i - 1] + test::rand_int(1, 5);
        const auto time = test::rand_ints(n, 1, 9);
        int best = INT_MAX;
        for (int mask = 0; mask < 1 << (n - 2); ++mask) {
            if (__builtin_popcount(static_cast<unsigned>(mask)) != k) continue;
            int total = 0, carried = 0, rate = time[0];
            for (int i = 1; i < n; ++i) {
                total += rate * (position[i] - position[i - 1]);
                carried += time[i];
                if (i < n - 1 && mask >> (i - 1) & 1) continue;
                rate = carried;
                carried = 0;
            }
            best = min(best, total);
        }
        CHECK_EQ(solve(position.back(), n, k, position, time), best);
    }
    return test::finish("3538");
}
