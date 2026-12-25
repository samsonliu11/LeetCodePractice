#include "test_util.h"

#include "../../C++/1335-minimum-difficulty-of-a-job-schedule.cpp"

static int brute(const vector<int>& jobs, int d) {
    int best = -1;
    const int n = jobs.size();
    for (int cuts = 0; cuts < 1 << (n - 1); ++cuts) {
        if (static_cast<int>(bitset<16>(cuts).count()) != d - 1) continue;
        int total = 0, hardest = 0;
        for (int i = 0; i < n; ++i) {
            hardest = max(hardest, jobs[i]);
            if (i == n - 1 || cuts >> i & 1) {
                total += hardest;
                hardest = 0;
            }
        }
        if (best < 0 || total < best) best = total;
    }
    return best;
}

int main() {
    const auto solve = [](vector<int> jobDifficulty, int d) {
        return Solution().minDifficulty(jobDifficulty, d);
    };
    CHECK_EQ(solve({6, 5, 4, 3, 2, 1}, 2), 7);
    CHECK_EQ(solve({9, 9, 9}, 4), -1);
    CHECK_EQ(solve({1, 1, 1}, 3), 3);
    for (int round = 0; round < 1500; ++round) {
        const auto jobs = test::rand_ints(test::rand_int(1, 9), 0, 12);
        const int d = test::rand_int(1, 10);
        CHECK_EQ(solve(jobs, d), brute(jobs, d));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<int>(300, 1000), 10), 10000);
    }), 100);
    return test::finish("1335");
}
