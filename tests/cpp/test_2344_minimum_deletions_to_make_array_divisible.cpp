#include "test_util.h"

#include "../../C++/2344-minimum-deletions-to-make-array-divisible.cpp"

static int solve(vector<int> nums, vector<int> numsDivide) {
    return Solution().minOperations(nums, numsDivide);
}

int main() {
    CHECK_EQ(solve({2, 3, 2, 4, 3}, {9, 6, 9, 3, 15}), 2);
    CHECK_EQ(solve({4, 3, 6}, {8, 2, 6, 10}), -1);
    for (int round = 0; round < 1000; ++round) {
        auto nums = test::rand_ints(test::rand_int(1, 8), 1, 12);
        const auto targets = test::rand_ints(test::rand_int(1, 3), 1, 40);
        const auto given = nums;
        sort(nums.begin(), nums.end());
        int expected = -1;
        for (size_t i = 0; i < nums.size() && expected < 0; ++i) {
            if (all_of(targets.begin(), targets.end(), [&](int y) { return y % nums[i] == 0; })) expected = static_cast<int>(i);
        }
        CHECK_EQ(solve(given, targets), expected);
    }
    return test::finish("2344");
}
