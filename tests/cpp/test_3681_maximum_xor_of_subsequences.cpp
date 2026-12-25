#include "test_util.h"

#include "../../C++/3681-maximum-xor-of-subsequences.cpp"

static int solve(vector<int> nums) {
    return Solution().maxXorSubsequences(nums);
}

int main() {
    CHECK_EQ(solve({1, 2, 3}), 3);
    CHECK_EQ(solve({5, 2}), 7);
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(2, 9);
        const auto nums = test::rand_ints(n, 0, round % 2 ? 63 : 1000000000);
        int expected = 0;
        for (int mask = 0; mask < 1 << n; ++mask) {
            int value = 0;
            for (int i = 0; i < n; ++i) value ^= mask >> i & 1 ? nums[i] : 0;
            expected = max(expected, value);
        }
        CHECK_EQ(solve(nums), expected);
    }
    return test::finish("3681");
}
