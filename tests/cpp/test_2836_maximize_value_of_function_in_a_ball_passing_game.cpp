#include "test_util.h"

#include "../../C++/2836-maximize-value-of-function-in-a-ball-passing-game.cpp"

static long long solve(vector<int> receiver, long long k) {
    return Solution().getMaxFunctionValue(receiver, k);
}

int main() {
    CHECK_EQ(solve({2, 0, 1}, 4LL), 6LL);
    CHECK_EQ(solve({1, 1, 1, 2, 3}, 3LL), 10LL);
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(1, 10), k = test::rand_int(1, 40);
        const auto receiver = test::rand_ints(n, 0, n - 1);
        long long best = 0;
        for (int i = 0; i < n; ++i) {
            long long score = i;
            for (int step = 0, at = i; step < k; ++step) score += at = receiver[at];
            best = max(best, score);
        }
        CHECK_EQ(solve(receiver, k), best);
    }
    vector<int> stay(100000);
    iota(stay.begin(), stay.end(), 0);
    CHECK_EQ(solve(stay, 10000000000LL), 99999LL * 10000000001LL);
    return test::finish("2836");
}
