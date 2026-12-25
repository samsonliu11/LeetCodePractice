#include "test_util.h"

#include "../../C++/3098-find-the-sum-of-subsequence-powers.cpp"

static int solve(vector<int> nums, int k) {
    return Solution().sumOfPowers(nums, k);
}

int main() {
    CHECK_EQ(solve({1, 2, 3, 4}, 3), 4);
    CHECK_EQ(solve({2, 2}, 2), 0);
    CHECK_EQ(solve({4, 3, -1}, 2), 10);
    for (int round = 0; round < 1000; ++round) {
        const int n = test::rand_int(2, 9), k = test::rand_int(2, n);
        auto nums = test::rand_ints(n, -15, 15);
        const auto given = nums;
        sort(nums.begin(), nums.end());
        long long expected = 0;
        for (int mask = 0; mask < 1 << n; ++mask) {
            if (__builtin_popcount(static_cast<unsigned>(mask)) != k) continue;
            int gap = INT_MAX, last = INT_MIN / 2;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) gap = min(gap, nums[i] - last), last = nums[i];
            }
            expected += gap;
        }
        CHECK_EQ(solve(given, k), static_cast<int>(expected));
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_ints(50, -100000000, 100000000), 25) > 0); }), 150);
    return test::finish("3098");
}
