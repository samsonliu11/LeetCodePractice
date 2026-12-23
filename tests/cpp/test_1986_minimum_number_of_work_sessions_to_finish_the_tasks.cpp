#include "test_util.h"

#include "../../C++/1986-minimum-number-of-work-sessions-to-finish-the-tasks.cpp"

// Tries every assignment of tasks to sessions.
static int brute(const vector<int>& tasks, size_t i, vector<int>& loads, int limit) {
    if (i == tasks.size()) return static_cast<int>(loads.size());
    loads.push_back(tasks[i]);
    int best = brute(tasks, i + 1, loads, limit);
    loads.pop_back();
    for (size_t session = 0; session < loads.size(); ++session) {
        if (loads[session] + tasks[i] > limit) continue;
        loads[session] += tasks[i];
        best = min(best, brute(tasks, i + 1, loads, limit));
        loads[session] -= tasks[i];
    }
    return best;
}

int main() {
    const auto solve = [](vector<int> tasks, int limit) { return Solution().minSessions(tasks, limit); };
    CHECK_EQ(solve({1, 2, 3}, 3), 2);
    CHECK_EQ(solve({3, 1, 3, 1, 1}, 8), 2);
    CHECK_EQ(solve({1, 2, 3, 4, 5}, 15), 1);
    for (int round = 0; round < 800; ++round) {
        vector<int> tasks(test::rand_int(1, 7));
        for (int& task : tasks) task = test::rand_int(1, 10);
        const int limit = test::rand_int(*max_element(tasks.begin(), tasks.end()), 15);
        vector<int> loads;
        CHECK_EQ(solve(tasks, limit), brute(tasks, 0, loads, limit));
    }
    const double ms = test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<int>(14, 10), 15), 14);
        CHECK_EQ(solve(vector<int>(14, 1), 14), 1);
    });
    CHECK_FAST(ms, 200);
    return test::finish("1986");
}
