#include "test_util.h"

#include "../../C++/3022-minimize-or-of-remaining-elements-using-operations.cpp"

static int solve(vector<int> nums, int k) {
    return Solution().minOrAfterOperations(nums, k);
}

int main() {
    CHECK_EQ(solve({3, 5, 3, 2, 7}, 2), 3);
    CHECK_EQ(solve({7, 3, 15, 14, 2, 8}, 4), 2);
    CHECK_EQ(solve({10, 7, 10, 3, 9, 14, 9, 4}, 1), 15);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 9), k = test::rand_int(0, n - 1);
        const auto nums = test::rand_ints(n, 0, round % 2 ? 15 : 1000);
        int expected = INT_MAX;
        for (int joins = 0; joins < 1 << (n - 1); ++joins) {
            if (__builtin_popcount(static_cast<unsigned>(joins)) > k) continue;
            int total = 0, group = nums[0];
            for (int i = 1; i < n; ++i) {
                if (joins >> (i - 1) & 1) {
                    group &= nums[i];
                } else {
                    total |= group;
                    group = nums[i];
                }
            }
            expected = min(expected, total | group);
        }
        CHECK_EQ(solve(nums, k), expected);
    }
    return test::finish("3022");
}
