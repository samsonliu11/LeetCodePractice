#include "test_util.h"

#include "../../C++/2183-count-array-pairs-divisible-by-k.cpp"

static long long solve(vector<int> nums, int k) {
    return Solution().countPairs(nums, k);
}

int main() {
    CHECK_EQ(solve({1, 2, 3, 4, 5}, 2), 7LL);
    CHECK_EQ(solve({1, 2, 3, 4}, 5), 0LL);
    for (int round = 0; round < 800; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 20), 1, 60);
        const int k = test::rand_int(1, 60);
        long long expected = 0;
        for (size_t i = 0; i < nums.size(); ++i) {
            for (size_t j = 0; j < i; ++j) expected += nums[i] * nums[j] % k == 0;
        }
        CHECK_EQ(solve(nums, k), expected);
    }
    CHECK_EQ(solve(vector<int>(100000, 83160), 83160), 4999950000LL);
    return test::finish("2183");
}
