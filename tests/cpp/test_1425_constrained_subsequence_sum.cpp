#include "test_util.h"

#include "../../C++/1425-constrained-subsequence-sum.cpp"

static int solve(vector<int> nums, int k) {
    return Solution().constrainedSubsetSum(nums, k);
}

int main() {
    CHECK_EQ(solve({10, 2, -10, 5, 20}, 2), 37);
    CHECK_EQ(solve({-1, -2, -3}, 1), -1);
    CHECK_EQ(solve({10, -2, -10, -5, 20}, 2), 23);
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(1, 10), k = test::rand_int(1, n);
        const auto nums = test::rand_ints(n, -10, 8);
        int expected = INT_MIN;
        for (int mask = 1; mask < 1 << n; ++mask) {
            int sum = 0, last = -1;
            bool good = true;
            for (int i = 0; i < n; ++i) {
                if (!(mask >> i & 1)) continue;
                good = good && (last < 0 || i - last <= k);
                last = i;
                sum += nums[i];
            }
            if (good) expected = max(expected, sum);
        }
        CHECK_EQ(solve(nums, k), expected);
    }
    return test::finish("1425");
}
