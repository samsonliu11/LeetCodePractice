#include "test_util.h"

#include "../../C++/3915-maximum-sum-of-alternating-subsequence-with-distance-at-least-k.cpp"

static long long solve(vector<int> nums, int k) {
    return Solution().maxAlternatingSum(nums, k);
}

int main() {
    CHECK_EQ(solve({5, 4, 2}, 2), 7LL);
    CHECK_EQ(solve({3, 5, 4, 2, 4}, 1), 14LL);
    CHECK_EQ(solve({5}, 1), 5LL);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 11), k = test::rand_int(1, n);
        const auto nums = test::rand_ints(n, 1, 8);
        long long expected = 0;
        for (int mask = 1; mask < 1 << n; ++mask) {
            vector<int> at;
            long long sum = 0;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) at.push_back(i), sum += nums[i];
            }
            bool legal = true;
            for (size_t i = 1; i < at.size(); ++i) {
                const int step = nums[at[i]] - nums[at[i - 1]];
                legal = legal && at[i] - at[i - 1] >= k && step != 0;
                if (i > 1) legal = legal && (step > 0) != (nums[at[i - 1]] > nums[at[i - 2]]);
            }
            if (legal) expected = max(expected, sum);
        }
        CHECK_EQ(solve(nums, k), expected);
    }
    vector<int> zigzag(100000);
    for (int i = 0; i < 100000; ++i) zigzag[i] = 100000 - i % 2;
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(zigzag, 1), 9999950000LL); }), 150);
    return test::finish("3915");
}
