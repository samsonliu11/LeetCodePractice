#include "test_util.h"

#include "../../C++/3739-count-subarrays-with-majority-element-ii.cpp"

static long long solve(vector<int> nums, int target) {
    return Solution().countMajoritySubarrays(nums, target);
}

int main() {
    CHECK_EQ(solve({1, 2, 2, 3}, 2), 5LL);
    CHECK_EQ(solve({1, 1, 1, 1}, 1), 10LL);
    CHECK_EQ(solve({1, 2, 3}, 4), 0LL);
    for (int round = 0; round < 1000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 16), 1, 3);
        const int target = test::rand_int(1, 3);
        long long expected = 0;
        for (size_t i = 0; i < nums.size(); ++i) {
            int count = 0;
            for (size_t j = i; j < nums.size(); ++j) {
                count += nums[j] == target;
                expected += 2 * count > static_cast<int>(j - i + 1);
            }
        }
        CHECK_EQ(solve(nums, target), expected);
    }
    CHECK_EQ(solve(vector<int>(100000, 7), 7), 5000050000LL);
    return test::finish("3739");
}
