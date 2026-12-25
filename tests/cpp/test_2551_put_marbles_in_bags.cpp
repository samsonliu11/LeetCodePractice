#include "test_util.h"

#include "../../C++/2551-put-marbles-in-bags.cpp"

static long long brute(const vector<int>& weights, int k) {
    const int n = weights.size();
    long long low = LLONG_MAX, high = 0;
    for (int cuts = 0; cuts < 1 << (n - 1); ++cuts) {
        if (static_cast<int>(bitset<16>(cuts).count()) != k - 1) continue;
        long long score = 0;
        for (int i = 0, start = 0; i < n; ++i) {
            if (i < n - 1 && !(cuts >> i & 1)) continue;
            score += weights[start] + weights[i];
            start = i + 1;
        }
        low = min(low, score);
        high = max(high, score);
    }
    return high - low;
}

int main() {
    const auto solve = [](vector<int> weights, int k) { return Solution().putMarbles(weights, k); };
    CHECK_EQ(solve({1, 3, 5, 1}, 2), 4LL);
    CHECK_EQ(solve({1, 3}, 2), 0LL);
    for (int round = 0; round < 1000; ++round) {
        const auto weights = test::rand_ints(test::rand_int(1, 9), 1, 20);
        const int k = test::rand_int(1, static_cast<int>(weights.size()));
        CHECK_EQ(solve(weights, k), brute(weights, k));
    }
    const auto weights = test::rand_ints(100000, 1, 1000000000);
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(weights, 50000) > 0);
        CHECK_EQ(solve(weights, 100000), 0LL);
    }), 200);
    return test::finish("2551");
}
