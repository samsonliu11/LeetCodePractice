#include "test_util.h"

#include "../../C++/2589-minimum-time-to-complete-all-tasks.cpp"

static int brute(const vector<vector<int>>& tasks, int horizon) {
    int best = horizon;
    for (int mask = 0; mask < 1 << horizon; ++mask) {
        const bool ok = all_of(tasks.begin(), tasks.end(), [&](const vector<int>& t) {
            int on = 0;
            for (int s = t[0]; s <= t[1]; ++s) on += mask >> (s - 1) & 1;
            return on >= t[2];
        });
        if (ok) best = min(best, static_cast<int>(bitset<32>(mask).count()));
    }
    return best;
}

int main() {
    const auto solve = [](vector<vector<int>> tasks) { return Solution().findMinimumTime(tasks); };
    CHECK_EQ(solve({{2, 3, 1}, {4, 5, 1}, {1, 5, 2}}), 2);
    CHECK_EQ(solve({{1, 3, 2}, {2, 5, 3}, {5, 6, 2}}), 4);
    CHECK_EQ(solve({{2000, 2000, 1}}), 1);
    for (int round = 0; round < 600; ++round) {
        vector<vector<int>> tasks(test::rand_int(1, 6));
        for (auto& task : tasks) {
            const int start = test::rand_int(1, 9), end = test::rand_int(start, 9);
            task = {start, end, test::rand_int(1, end - start + 1)};
        }
        CHECK_EQ(solve(tasks), brute(tasks, 9));
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(vector<vector<int>>(2000, {1, 2000, 2000})), 2000); }), 100);
    return test::finish("2589");
}
