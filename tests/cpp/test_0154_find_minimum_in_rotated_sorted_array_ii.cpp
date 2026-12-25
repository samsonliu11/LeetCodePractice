#include "test_util.h"

#include "../../C++/0154-find-minimum-in-rotated-sorted-array-ii.cpp"

static int solve(vector<int> nums) {
    return Solution().findMin(nums);
}

int main() {
    CHECK_EQ(solve({1, 3, 5}), 1);
    CHECK_EQ(solve({2, 2, 2, 0, 1}), 0);
    for (int round = 0; round < 3000; ++round) {
        auto nums = test::rand_ints(test::rand_int(1, 12), -4, round % 2 ? 4 : -2);
        sort(nums.begin(), nums.end());
        const int expected = nums[0];
        rotate(nums.begin(), nums.begin() + test::rand_int(0, static_cast<int>(nums.size()) - 1), nums.end());
        CHECK_EQ(solve(nums), expected);
    }
    return test::finish("154");
}
