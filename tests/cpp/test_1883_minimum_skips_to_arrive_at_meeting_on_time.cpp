#include "test_util.h"

#include "../../C++/1883-minimum-skips-to-arrive-at-meeting-on-time.cpp"

static int solve(vector<int> dist, int speed, int hoursBefore) {
    return Solution().minSkips(dist, speed, hoursBefore);
}

int main() {
    CHECK_EQ(solve({1, 3, 2}, 4, 2), 1);
    CHECK_EQ(solve({7, 3, 5, 5}, 2, 10), 2);
    CHECK_EQ(solve({7, 3, 5, 5}, 1, 10), -1);
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(1, 7), speed = test::rand_int(1, 6), hours = test::rand_int(1, 12);
        const auto dist = test::rand_ints(n, 1, 8);
        int best = -1;
        for (int mask = 0; mask < 1 << (n - 1); ++mask) {
            int time = 0;
            for (int i = 0; i < n; ++i) {
                time += dist[i];
                while (i + 1 < n && !(mask >> i & 1) && time % speed) ++time;
            }
            const int skips = __builtin_popcount(static_cast<unsigned>(mask));
            if (time <= hours * speed && (best < 0 || skips < best)) best = skips;
        }
        CHECK_EQ(solve(dist, speed, hours), best);
    }
    // Roads of 0.1 h with exactly 100 h: only the 99 rests at whole hours cost nothing.
    CHECK_EQ(solve(vector<int>(1000, 100000), 1000000, 100), 900);
    return test::finish("1883");
}
