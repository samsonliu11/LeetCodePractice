#include "test_util.h"

#include "../../C++/1834-single-threaded-cpu.cpp"

static vector<int> brute(const vector<vector<int>>& tasks) {
    vector<int> order;
    vector<bool> done(tasks.size(), false);
    long long now = 0;
    while (order.size() < tasks.size()) {
        int pick = -1;
        long long nextArrival = LLONG_MAX;
        for (int i = 0; i < static_cast<int>(tasks.size()); ++i) {
            if (done[i]) continue;
            nextArrival = min<long long>(nextArrival, tasks[i][0]);
            if (tasks[i][0] <= now && (pick < 0 || tasks[i][1] < tasks[pick][1])) pick = i;
        }
        if (pick < 0) {
            now = nextArrival;
            continue;
        }
        done[pick] = true;
        order.push_back(pick);
        now += tasks[pick][1];
    }
    return order;
}

static vector<int> solve(vector<vector<int>> tasks) { return Solution().getOrder(tasks); }

int main() {
    CHECK_EQ(solve({{1, 2}, {2, 4}, {3, 2}, {4, 1}}), (vector<int>{0, 2, 3, 1}));
    CHECK_EQ(solve({{7, 10}, {7, 12}, {7, 5}, {7, 4}, {7, 2}}), (vector<int>{4, 3, 2, 0, 1}));
    CHECK_EQ(solve({{1000000000, 1000000000}}), (vector<int>{0}));
    for (int round = 0; round < 2000; ++round) {
        const int scale = round % 4 == 0 ? 100000000 : 1;
        vector<vector<int>> tasks(test::rand_int(1, 10));
        for (auto& task : tasks) task = {test::rand_int(1, 10) * scale, test::rand_int(1, 5) * scale};
        CHECK_EQ(solve(tasks), brute(tasks));
    }
    // Total time reaches 10^14, far beyond 32 bits.
    vector<vector<int>> large(100000, {1, 1000000000});
    vector<int> expected(large.size());
    iota(expected.begin(), expected.end(), 0);
    vector<int> actual;
    const double ms = test::elapsed_ms([&] { actual = solve(large); });
    CHECK(actual == expected);
    CHECK_FAST(ms, 1000);
    return test::finish("1834");
}
