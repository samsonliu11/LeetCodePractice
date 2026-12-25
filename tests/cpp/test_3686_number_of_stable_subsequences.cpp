#include "test_util.h"

#include "../../C++/3686-number-of-stable-subsequences.cpp"

static int solve(vector<int> nums) {
    return Solution().countStableSubsequences(nums);
}

int main() {
    CHECK_EQ(solve({1, 3, 5}), 6);
    CHECK_EQ(solve({2, 3, 4, 2}), 14);
    for (int round = 0; round < 500; ++round) {
        const int n = test::rand_int(1, 11);
        const auto nums = test::rand_ints(n, 1, 9);
        int expected = 0;
        for (int mask = 1; mask < 1 << n; ++mask) {
            int run = 0, last = -1;
            bool good = true;
            for (int i = 0; i < n; ++i) {
                if (!(mask >> i & 1)) continue;
                run = nums[i] % 2 == last ? run + 1 : 1;
                last = nums[i] % 2;
                good = good && run < 3;
            }
            expected += good;
        }
        CHECK_EQ(solve(nums), expected);
    }
    return test::finish("3686");
}
