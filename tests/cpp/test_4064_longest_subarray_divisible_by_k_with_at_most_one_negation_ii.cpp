#include "test_util.h"

#include "../../C++/4064-longest-subarray-divisible-by-k-with-at-most-one-negation-ii.cpp"

static int solve(vector<int> nums, int k) {
    return Solution().longestSubarray(nums, k);
}

int main() {
    CHECK_EQ(solve({4, 1, 2}, 3), 3);
    CHECK_EQ(solve({5, 3, 4}, 7), 2);
    CHECK_EQ(solve({2, 2, 5}, 6), 2);
    for (int round = 0; round < 2000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 12), -9, 9);
        const int k = test::rand_int(1, 14);
        int expected = 0;
        for (size_t i = 0; i < nums.size(); ++i) {
            int sum = 0;
            for (size_t j = i; j < nums.size(); ++j) {
                sum += nums[j];
                bool good = sum % k == 0;
                for (size_t t = i; t <= j; ++t) good = good || (sum - 2 * nums[t]) % k == 0;
                if (good) expected = max(expected, static_cast<int>(j - i + 1));
            }
        }
        CHECK_EQ(solve(nums, k), expected);
    }
    vector<int> stubborn(100000, 3000);
    stubborn[99999] = 1;
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(stubborn, 3000), 99999);
        CHECK(solve(test::rand_ints(100000, -100000, 100000), 3000) > 0);
    }), 1500);
    return test::finish("4064");
}
