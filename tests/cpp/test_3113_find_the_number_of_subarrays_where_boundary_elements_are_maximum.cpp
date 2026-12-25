#include "test_util.h"

#include "../../C++/3113-find-the-number-of-subarrays-where-boundary-elements-are-maximum.cpp"

static long long solve(vector<int> nums) {
    return Solution().numberOfSubarrays(nums);
}

int main() {
    CHECK_EQ(solve({1, 4, 3, 3, 2}), 6LL);
    CHECK_EQ(solve({3, 3, 3}), 6LL);
    CHECK_EQ(solve({1}), 1LL);
    for (int round = 0; round < 1000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 14), 1, 5);
        long long expected = 0;
        for (size_t i = 0; i < nums.size(); ++i) {
            int highest = 0;
            for (size_t j = i; j < nums.size(); ++j) {
                highest = max(highest, nums[j]);
                expected += nums[i] == highest && nums[j] == highest;
            }
        }
        CHECK_EQ(solve(nums), expected);
    }
    CHECK_EQ(solve(vector<int>(100000, 3)), 5000050000LL);
    return test::finish("3113");
}
