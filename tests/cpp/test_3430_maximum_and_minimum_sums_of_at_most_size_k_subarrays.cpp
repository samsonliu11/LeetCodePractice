#include "test_util.h"

#include "../../C++/3430-maximum-and-minimum-sums-of-at-most-size-k-subarrays.cpp"

static long long solve(vector<int> nums, int k) {
    return Solution().minMaxSubarraySum(nums, k);
}

int main() {
    CHECK_EQ(solve({1, 2, 3}, 2), 20LL);
    CHECK_EQ(solve({1, -3, 1}, 2), -6LL);
    for (int round = 0; round < 1500; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 14), -6, 6);
        const int k = test::rand_int(1, static_cast<int>(nums.size()));
        long long expected = 0;
        for (size_t i = 0; i < nums.size(); ++i) {
            int low = INT_MAX, high = INT_MIN;
            for (size_t j = i; j < nums.size() && j < i + static_cast<size_t>(k); ++j) {
                low = min(low, nums[j]);
                high = max(high, nums[j]);
                expected += low + high;
            }
        }
        CHECK_EQ(solve(nums, k), expected);
    }
    CHECK_EQ(solve(vector<int>(80000, 1000000), 80000), 6400080000000000LL);
    return test::finish("3430");
}
