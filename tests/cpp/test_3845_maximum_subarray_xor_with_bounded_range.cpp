#include "test_util.h"

#include "../../C++/3845-maximum-subarray-xor-with-bounded-range.cpp"

static int solve(vector<int> nums, int k) {
    return Solution().maxXor(nums, k);
}

int main() {
    CHECK_EQ(solve({5, 4, 5, 6}, 2), 7);
    CHECK_EQ(solve({5, 4, 5, 6}, 1), 6);
    for (int round = 0; round < 1500; ++round) {
        const int top = round % 2 ? 15 : 32767;
        const auto nums = test::rand_ints(test::rand_int(1, 14), 0, top);
        const int k = test::rand_int(0, top);
        int expected = 0;
        for (size_t i = 0; i < nums.size(); ++i) {
            int low = INT_MAX, high = 0, value = 0;
            for (size_t j = i; j < nums.size(); ++j) {
                low = min(low, nums[j]);
                high = max(high, nums[j]);
                value ^= nums[j];
                if (high - low <= k) expected = max(expected, value);
            }
        }
        CHECK_EQ(solve(nums, k), expected);
    }
    return test::finish("3845");
}
