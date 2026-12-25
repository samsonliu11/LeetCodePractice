#include "test_util.h"

#include "../../C++/3209-number-of-subarrays-with-and-value-of-k.cpp"

static long long solve(vector<int> nums, int k) {
    return Solution().countSubarrays(nums, k);
}

int main() {
    CHECK_EQ(solve({1, 1, 1}, 1), 6LL);
    CHECK_EQ(solve({1, 1, 2}, 1), 3LL);
    CHECK_EQ(solve({1, 2, 3}, 2), 2LL);
    for (int round = 0; round < 1500; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 14), 0, 7);
        const int k = test::rand_int(0, 7);
        long long expected = 0;
        for (size_t i = 0; i < nums.size(); ++i) {
            for (size_t j = i, value = 7; j < nums.size(); ++j) expected += (value &= static_cast<size_t>(nums[j])) == static_cast<size_t>(k);
        }
        CHECK_EQ(solve(nums, k), expected);
    }
    CHECK_EQ(solve(vector<int>(100000, 5), 5), 5000050000LL);
    return test::finish("3209");
}
