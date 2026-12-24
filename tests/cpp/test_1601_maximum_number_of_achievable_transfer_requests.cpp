#include "test_util.h"

#include "../../C++/1601-maximum-number-of-achievable-transfer-requests.cpp"

static int brute(int n, const vector<vector<int>>& requests) {
    int best = 0;
    for (int mask = 0; mask < 1 << requests.size(); ++mask) {
        vector<int> net(n);
        int count = 0;
        for (size_t i = 0; i < requests.size(); ++i) {
            if (!(mask >> i & 1)) continue;
            --net[requests[i][0]];
            ++net[requests[i][1]];
            ++count;
        }
        if (net == vector<int>(n)) best = max(best, count);
    }
    return best;
}

int main() {
    const auto solve = [](int n, vector<vector<int>> requests) { return Solution().maximumRequests(n, requests); };
    CHECK_EQ(solve(5, {{0, 1}, {1, 0}, {0, 1}, {1, 2}, {2, 0}, {3, 4}}), 5);
    CHECK_EQ(solve(3, {{0, 0}, {1, 2}, {2, 1}}), 3);
    CHECK_EQ(solve(4, {{0, 3}, {3, 1}, {1, 2}, {2, 0}}), 4);
    CHECK_EQ(solve(1, {{0, 0}}), 1);
    CHECK_EQ(solve(2, {{0, 1}}), 0);
    for (int round = 0; round < 600; ++round) {
        const int n = test::rand_int(1, 5);
        const auto requests = test::rand_grid(test::rand_int(1, 9), 2, 0, n - 1);
        CHECK_EQ(solve(n, requests), brute(n, requests));
    }
    const auto large = test::rand_grid(16, 2, 0, 19);
    CHECK_EQ(solve(20, large), brute(20, large));
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(20, vector<vector<int>>(16, {7, 7})), 16); }), 50);
    return test::finish("1601");
}
