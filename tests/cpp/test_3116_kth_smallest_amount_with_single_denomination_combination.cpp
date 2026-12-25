#include "test_util.h"

#include "../../C++/3116-kth-smallest-amount-with-single-denomination-combination.cpp"

static long long solve(vector<int> coins, int k) {
    return Solution().findKthSmallest(coins, k);
}

int main() {
    CHECK_EQ(solve({3, 6, 9}, 3), 9LL);
    CHECK_EQ(solve({5, 2}, 7), 12LL);
    for (int round = 0; round < 500; ++round) {
        set<int> chosen;
        for (int i = test::rand_int(1, 5); i > 0; --i) chosen.insert(test::rand_int(1, 25));
        const vector<int> coins(chosen.begin(), chosen.end());
        const int k = test::rand_int(1, 200);
        int x = 0;
        for (int found = 0; found < k;) {
            ++x;
            found += any_of(coins.begin(), coins.end(), [&](int c) { return x % c == 0; });
        }
        CHECK_EQ(solve(coins, k), static_cast<long long>(x));
    }
    CHECK_EQ(solve({25}, 2000000000), 50000000000LL);
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve({11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25}, 2000000000) > 0);
    }), 200);
    return test::finish("3116");
}
