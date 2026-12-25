#include "test_util.h"

#include "../../C++/4114-count-consistent-subarrays-ii.cpp"

static long long solve(vector<int> nums) {
    return Solution().countConsistent(nums);
}

int main() {
    CHECK_EQ(solve({5, 3, 1, 2}), 6LL);
    CHECK_EQ(solve({1, 1, 1}), 6LL);
    CHECK_EQ(solve({0}), 1LL);
    for (int round = 0; round < 2000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 14), 0, round % 2 ? 7 : 30);
        long long expected = 0;
        for (size_t i = 0; i < nums.size(); ++i) {
            int low = INT_MAX, common = -1;
            for (size_t j = i; j < nums.size(); ++j) {
                low = min(low, nums[j]);
                common &= nums[j];
                expected += low == common;
            }
        }
        CHECK_EQ(solve(nums), expected);
    }
    vector<int> bits(200000);
    for (int i = 0; i < 200000; ++i) bits[i] = 1048575 ^ 1 << i % 20;
    for (int& x : bits) x = min(x, 1000000);
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(bits) > 0); }), 500);
    return test::finish("4114");
}
