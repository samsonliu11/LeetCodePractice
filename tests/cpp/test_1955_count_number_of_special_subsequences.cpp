#include "test_util.h"

#include "../../C++/1955-count-number-of-special-subsequences.cpp"

static int solve(vector<int> nums) {
    return Solution().countSpecialSubsequences(nums);
}

int main() {
    CHECK_EQ(solve({0, 1, 2, 2}), 3);
    CHECK_EQ(solve({2, 2, 0, 0}), 0);
    CHECK_EQ(solve({0, 1, 2, 0, 1, 2}), 7);
    for (int round = 0; round < 500; ++round) {
        const int n = test::rand_int(1, 11);
        const auto nums = test::rand_ints(n, 0, 2);
        int expected = 0;
        for (int mask = 1; mask < 1 << n; ++mask) {
            vector<int> part;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) part.push_back(nums[i]);
            }
            expected += is_sorted(part.begin(), part.end()) && set<int>(part.begin(), part.end()).size() == 3;
        }
        CHECK_EQ(solve(nums), expected);
    }
    return test::finish("1955");
}
