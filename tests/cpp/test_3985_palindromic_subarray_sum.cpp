#include "test_util.h"

#include "../../C++/3985-palindromic-subarray-sum.cpp"

static long long solve(vector<int> nums) {
    return Solution().getSum(nums);
}

int main() {
    CHECK_EQ(solve({10, 10}), 20LL);
    CHECK_EQ(solve({1, 2, 3, 2, 1, 5, 6}), 9LL);
    CHECK_EQ(solve({7, 1, 2, 1, 7, 3, 4, 3, 4}), 18LL);
    CHECK_EQ(solve({1, 2, 3, 4, 5}), 5LL);
    CHECK_EQ(solve({1000}), 1000LL);
    for (int round = 0; round < 2000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 16), 1, 3);
        long long expected = 0;
        for (auto i = nums.begin(); i != nums.end(); ++i) {
            for (auto j = i + 1; j != nums.end() + 1; ++j) {
                if (equal(i, j, make_reverse_iterator(j))) expected = max(expected, accumulate(i, j, 0LL));
            }
        }
        CHECK_EQ(solve(nums), expected);
    }
    CHECK_EQ(solve(vector<int>(100000, 1000000000)), 100000000000000LL);
    return test::finish("3985");
}
