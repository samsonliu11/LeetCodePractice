#include "test_util.h"

#include "../../C++/3449-maximize-the-minimum-game-score.cpp"

static long long solve(vector<int> points, int m) {
    return Solution().maxScore(points, m);
}

int main() {
    CHECK_EQ(solve({2, 4}, 3), 4LL);
    CHECK_EQ(solve({1, 2, 3}, 5), 2LL);
    for (int round = 0; round < 300; ++round) {
        const int n = test::rand_int(2, 4), m = test::rand_int(1, 11);
        const auto points = test::rand_ints(n, 1, 6);
        // All walks that stay on the board.
        long long best = 0;
        for (int mask = 0; mask < 1 << (m - 1); ++mask) {
            vector<long long> score(n);
            int at = 0;
            score[0] = points[0];
            for (int step = 0; step < m; ++step) {
                best = max(best, *min_element(score.begin(), score.end()));
                if (step == m - 1) break;
                at += mask >> step & 1 ? 1 : -1;
                if (at < 0 || at >= n) break;
                score[at] += points[at];
            }
        }
        CHECK_EQ(solve(points, m), best);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(vector<int>(50000, 1000000), 1000000000) > 0); }), 60);
    return test::finish("3449");
}
