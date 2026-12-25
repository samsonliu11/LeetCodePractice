#include "test_util.h"

#include "../../C++/1862-sum-of-floored-pairs.cpp"

static int solve(vector<int> nums) {
    return Solution().sumOfFlooredPairs(nums);
}

int main() {
    CHECK_EQ(solve({2, 5, 9}), 10);
    CHECK_EQ(solve({7, 7, 7, 7, 7, 7, 7}), 49);
    for (int round = 0; round < 500; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 20), 1, 40);
        int expected = 0;
        for (int a : nums) {
            for (int b : nums) expected += a / b;
        }
        CHECK_EQ(solve(nums), expected);
    }
    CHECK_EQ(solve(vector<int>(100000, 1)), static_cast<int>(10000000000LL % 1000000007));
    return test::finish("1862");
}
