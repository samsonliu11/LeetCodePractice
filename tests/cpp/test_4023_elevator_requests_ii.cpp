#include "test_util.h"

#include "../../C++/4023-elevator-requests-ii.cpp"

static long long solve(int n, int start, vector<int> requests) {
    return Solution().elevatorRequests(n, start, requests);
}

int main() {
    CHECK_EQ(solve(6, 4, {1, 5}), 6LL);
    CHECK_EQ(solve(8, 3, {3, 7, 1}), 10LL);
    CHECK_EQ(solve(10, 5, {0, 2, 9}), 22LL);
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(1, 25);
        set<int> chosen;
        for (int i = test::rand_int(1, 6); i > 0; --i) chosen.insert(test::rand_int(0, n - 1));
        vector<int> order(chosen.begin(), chosen.end());
        const int start = test::rand_int(0, n - 1);
        long long best = LLONG_MAX;
        do {
            long long time = 0, total = 0;
            int at = start;
            for (int x : order) time += abs(x - at), at = x, total += time;
            best = min(best, total);
        } while (next_permutation(order.begin(), order.end()));
        CHECK_EQ(solve(n, start, order), best);
    }
    vector<int> many(1500);
    for (int i = 0; i < 1500; ++i) many[i] = i * 600000;
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(1000000000, 450000001, many) > 0); }), 80);
    return test::finish("4023");
}
