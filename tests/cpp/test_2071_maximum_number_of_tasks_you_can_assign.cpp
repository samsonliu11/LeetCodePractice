#include "test_util.h"

#include "../../C++/2071-maximum-number-of-tasks-you-can-assign.cpp"

static int brute(const vector<int>& tasks, const vector<int>& workers, int pills, int strength) {
    const function<int(size_t, int, int)> best = [&](size_t w, int done, int left) -> int {
        if (w == workers.size()) return 0;
        int result = best(w + 1, done, left);
        for (size_t t = 0; t < tasks.size(); ++t) {
            if (done >> t & 1) continue;
            if (workers[w] >= tasks[t]) result = max(result, 1 + best(w + 1, done | 1 << t, left));
            else if (left && static_cast<long long>(workers[w]) + strength >= tasks[t])
                result = max(result, 1 + best(w + 1, done | 1 << t, left - 1));
        }
        return result;
    };
    return best(0, 0, pills);
}

int main() {
    const auto solve = [](vector<int> tasks, vector<int> workers, int pills, int strength) {
        return Solution().maxTaskAssign(tasks, workers, pills, strength);
    };
    CHECK_EQ(solve({3, 2, 1}, {0, 3, 3}, 1, 1), 3);
    CHECK_EQ(solve({5, 4}, {0, 0, 0}, 1, 5), 1);
    CHECK_EQ(solve({10, 15, 30}, {0, 10, 10, 10, 10}, 3, 10), 2);
    CHECK_EQ(solve({1000000000}, {1000000000}, 1, 1000000000), 1);
    CHECK_EQ(solve({1}, {0}, 0, 1000000000), 0);
    for (int round = 0; round < 3000; ++round) {
        const auto tasks = test::rand_ints(test::rand_int(1, 5), 0, 12);
        const auto workers = test::rand_ints(test::rand_int(1, 5), 0, 10);
        const int pills = test::rand_int(0, workers.size()), strength = test::rand_int(0, 8);
        CHECK_EQ(solve(tasks, workers, pills, strength), brute(tasks, workers, pills, strength));
    }
    const auto tasks = test::rand_ints(50000, 0, 1000000000), workers = test::rand_ints(50000, 0, 1000000000);
    CHECK_FAST(test::elapsed_ms([&] { solve(tasks, workers, 25000, 200000000); }), 200);
    return test::finish("2071");
}
