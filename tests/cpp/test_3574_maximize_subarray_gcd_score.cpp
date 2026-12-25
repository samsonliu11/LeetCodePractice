#include "test_util.h"

#include "../../C++/3574-maximize-subarray-gcd-score.cpp"

static long long solve(vector<int> nums, int k) {
    return Solution().maxGCDScore(nums, k);
}

int main() {
    CHECK_EQ(solve({2, 4}, 1), 8LL);
    CHECK_EQ(solve({3, 5, 7}, 2), 14LL);
    CHECK_EQ(solve({5, 5, 5}, 1), 15LL);
    for (int round = 0; round < 600; ++round) {
        const int n = test::rand_int(1, 7), k = test::rand_int(1, n);
        const auto nums = test::rand_ints(n, 1, 24);
        long long expected = 0;
        for (int mask = 0; mask < 1 << n; ++mask) {
            if (__builtin_popcount(static_cast<unsigned>(mask)) > k) continue;
            for (int i = 0; i < n; ++i) {
                int common = 0;
                for (int j = i; j < n; ++j) {
                    common = gcd(common, mask >> j & 1 ? 2 * nums[j] : nums[j]);
                    expected = max(expected, static_cast<long long>(common) * (j - i + 1));
                }
            }
        }
        CHECK_EQ(solve(nums, k), expected);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_ints(1500, 1, 1000000000), 700) > 0); }), 200);
    return test::finish("3574");
}
