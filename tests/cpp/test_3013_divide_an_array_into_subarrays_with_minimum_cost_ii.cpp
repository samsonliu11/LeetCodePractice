#include "test_util.h"

#include "../../C++/3013-divide-an-array-into-subarrays-with-minimum-cost-ii.cpp"

static long long solve(vector<int> nums, int k, int dist) {
    return Solution().minimumCost(nums, k, dist);
}

int main() {
    CHECK_EQ(solve({1, 3, 2, 6, 4, 2}, 3, 3), 5LL);
    CHECK_EQ(solve({10, 1, 2, 2, 2, 1}, 4, 3), 15LL);
    CHECK_EQ(solve({10, 8, 18, 9}, 3, 1), 36LL);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(3, 10), k = test::rand_int(3, n), dist = test::rand_int(k - 2, n - 2);
        const auto nums = test::rand_ints(n, 1, 20);
        long long expected = LLONG_MAX;
        for (int mask = 0; mask < 1 << n; mask += 2) {
            if (__builtin_popcount(static_cast<unsigned>(mask)) != k - 1) continue;
            const int first = __builtin_ctz(static_cast<unsigned>(mask)), last = 31 - __builtin_clz(static_cast<unsigned>(mask));
            if (last - first > dist) continue;
            long long sum = nums[0];
            for (int i = 0; i < n; ++i) sum += mask >> i & 1 ? nums[i] : 0;
            expected = min(expected, sum);
        }
        CHECK_EQ(solve(nums, k, dist), expected);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_ints(100000, 1, 1000000000), 25000, 50000) > 0); }), 400);
    return test::finish("3013");
}
