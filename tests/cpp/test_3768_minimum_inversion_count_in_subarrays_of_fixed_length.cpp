#include "test_util.h"

#include "../../C++/3768-minimum-inversion-count-in-subarrays-of-fixed-length.cpp"

static long long solve(vector<int> nums, int k) {
    return Solution().minInversionCount(nums, k);
}

int main() {
    CHECK_EQ(solve({3, 1, 2, 5, 4}, 3), 0LL);
    CHECK_EQ(solve({5, 3, 2, 1}, 4), 6LL);
    CHECK_EQ(solve({2, 1}, 1), 0LL);
    for (int round = 0; round < 1000; ++round) {
        const int n = test::rand_int(1, 14), k = test::rand_int(1, n);
        const auto nums = test::rand_ints(n, 1, 9);
        long long expected = LLONG_MAX;
        for (int start = 0; start + k <= n; ++start) {
            long long count = 0;
            for (int i = start; i < start + k; ++i) {
                for (int j = i + 1; j < start + k; ++j) count += nums[i] > nums[j];
            }
            expected = min(expected, count);
        }
        CHECK_EQ(solve(nums, k), expected);
    }
    vector<int> falling(100000);
    for (int i = 0; i < 100000; ++i) falling[i] = 100000 - i;
    CHECK_EQ(solve(falling, 100000), 4999950000LL);
    return test::finish("3768");
}
