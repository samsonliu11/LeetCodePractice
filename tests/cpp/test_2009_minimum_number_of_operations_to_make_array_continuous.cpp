#include "test_util.h"

#include "../../C++/2009-minimum-number-of-operations-to-make-array-continuous.cpp"

static int solve(vector<int> nums) {
    return Solution().minOperations(nums);
}

int main() {
    CHECK_EQ(solve({4, 2, 5, 3}), 0);
    CHECK_EQ(solve({1, 2, 3, 5, 6}), 1);
    CHECK_EQ(solve({1, 10, 100, 1000}), 3);
    for (int round = 0; round < 1000; ++round) {
        const int n = test::rand_int(1, 10);
        const auto nums = test::rand_ints(n, 1, 20);
        int expected = n;
        for (int low = 1; low <= 20; ++low) {
            set<int> inside;
            for (int x : nums) {
                if (low <= x && x < low + n) inside.insert(x);
            }
            expected = min(expected, n - static_cast<int>(inside.size()));
        }
        CHECK_EQ(solve(nums), expected);
    }
    return test::finish("2009");
}
