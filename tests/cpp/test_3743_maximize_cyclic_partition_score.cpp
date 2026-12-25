#include "test_util.h"

#include "../../C++/3743-maximize-cyclic-partition-score.cpp"

static long long solve(vector<int> nums, int k) {
    return Solution().maximumScore(nums, k);
}

int main() {
    CHECK_EQ(solve({1, 2, 3, 3}, 2), 3LL);
    CHECK_EQ(solve({1, 2, 3, 3}, 1), 2LL);
    CHECK_EQ(solve({1, 2, 3, 3}, 4), 3LL);
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(1, 8), k = test::rand_int(1, n);
        const auto nums = test::rand_ints(n, 1, 12);
        long long expected = 0;
        for (int shift = 0; shift < n; ++shift) {
            auto turned = nums;
            rotate(turned.begin(), turned.begin() + shift, turned.end());
            for (int mask = 0; mask < 1 << (n - 1); ++mask) {
                if (__builtin_popcount(static_cast<unsigned>(mask)) >= k) continue;
                long long total = 0;
                int low = turned[0], high = turned[0];
                for (int i = 1; i <= n; ++i) {
                    if (i == n || mask >> (i - 1) & 1) {
                        total += high - low;
                        if (i < n) low = high = turned[i];
                    } else {
                        low = min(low, turned[i]);
                        high = max(high, turned[i]);
                    }
                }
                expected = max(expected, total);
            }
        }
        CHECK_EQ(solve(nums, k), expected);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_ints(1000, 1, 1000000000), 1000) > 0); }), 60);
    return test::finish("3743");
}
