#include "test_util.h"

#include "../../C++/3757-number-of-effective-subsequences.cpp"

static int solve(vector<int> nums) {
    return Solution().countEffective(nums);
}

int main() {
    CHECK_EQ(solve({1, 2, 3}), 3);
    CHECK_EQ(solve({7, 4, 6}), 4);
    CHECK_EQ(solve({8, 8}), 1);
    CHECK_EQ(solve({2, 2, 1}), 5);
    for (int round = 0; round < 8; ++round) {
        const int n = test::rand_int(1, 9);
        const auto nums = test::rand_ints(n, 1, round % 2 ? 15 : 1000000);
        int full = 0, expected = 0;
        for (int x : nums) full |= x;
        for (int mask = 1; mask < 1 << n; ++mask) {
            int rest = 0;
            for (int i = 0; i < n; ++i) rest |= mask >> i & 1 ? 0 : nums[i];
            expected += rest < full;
        }
        CHECK_EQ(solve(nums), expected);
    }
    CHECK_EQ(solve(vector<int>(100000, 1000000)), 1);
    return test::finish("3757");
}
