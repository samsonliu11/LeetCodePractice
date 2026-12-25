#include "test_util.h"

#include "../../C++/2584-split-the-array-to-make-coprime-products.cpp"

static int solve(vector<int> nums) {
    return Solution().findValidSplit(nums);
}

int main() {
    CHECK_EQ(solve({4, 7, 8, 15, 3, 5}), 2);
    CHECK_EQ(solve({4, 7, 15, 8, 3, 5}), -1);
    for (int round = 0; round < 1000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 8), 1, 40);
        const int n = static_cast<int>(nums.size());
        int expected = -1;
        for (int i = 0; i + 1 < n && expected < 0; ++i) {
            bool good = true;
            for (int a = 0; a <= i; ++a) {
                for (int b = i + 1; b < n; ++b) good = good && gcd(nums[a], nums[b]) == 1;
            }
            if (good) expected = i;
        }
        CHECK_EQ(solve(nums), expected);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(vector<int>(10000, 999983)), -1); }), 150);
    return test::finish("2584");
}
