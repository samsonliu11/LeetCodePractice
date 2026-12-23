#include "test_util.h"

#include "../../C++/1882-process-tasks-using-servers.cpp"

// Second-by-second simulation of the statement.
static vector<int> brute(const vector<int>& servers, const vector<int>& tasks) {
    vector<int> freeAt(servers.size(), 0), result;
    for (int now = 0; result.size() < tasks.size(); ++now) {
        while (result.size() < tasks.size() && static_cast<int>(result.size()) <= now) {
            int pick = -1;
            for (int i = 0; i < static_cast<int>(servers.size()); ++i) {
                if (freeAt[i] <= now && (pick < 0 || servers[i] < servers[pick])) pick = i;
            }
            if (pick < 0) break;
            freeAt[pick] = now + tasks[result.size()];
            result.push_back(pick);
        }
    }
    return result;
}

static vector<int> solve(vector<int> servers, vector<int> tasks) {
    return Solution().assignTasks(servers, tasks);
}

int main() {
    CHECK_EQ(solve({3, 3, 2}, {1, 2, 3, 2, 1, 2}), (vector<int>{2, 2, 0, 2, 1, 2}));
    CHECK_EQ(solve({5, 1, 4, 3, 2}, {2, 1, 2, 4, 5, 2, 1}), (vector<int>{1, 4, 1, 4, 1, 3, 2}));
    for (int round = 0; round < 2000; ++round) {
        vector<int> servers(test::rand_int(1, 4)), tasks(test::rand_int(1, 12));
        for (int& weight : servers) weight = test::rand_int(1, 3);
        for (int& time : tasks) time = test::rand_int(1, 8);
        CHECK_EQ(solve(servers, tasks), brute(servers, tasks));
    }
    // One server and 2 * 10^5 long tasks push the clock to 4 * 10^10.
    CHECK(solve({1}, vector<int>(200000, 200000)) == vector<int>(200000, 0));
    vector<int> servers(200000), tasks(200000);
    for (int& weight : servers) weight = test::rand_int(1, 200000);
    for (int& time : tasks) time = test::rand_int(1, 200000);
    const double ms = test::elapsed_ms([&] { CHECK(solve(servers, tasks).size() == 200000); });
    CHECK_FAST(ms, 1500);
    return test::finish("1882");
}
