#include "test_util.h"

#include "../../C++/2302-count-subarrays-with-score-less-than-k.cpp"

static long long solve(vector<int> nums, long long k) {
    return Solution().countSubarrays(nums, k);
}

int main() {
    CHECK_EQ(solve({2, 1, 4, 3, 5}, 10LL), 6LL);
    CHECK_EQ(solve({1, 1, 1}, 5LL), 5LL);
    for (int round = 0; round < 1000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 14), 1, 9);
        const long long k = test::rand_int(1, 300);
        long long expected = 0;
        for (size_t i = 0; i < nums.size(); ++i) {
            long long sum = 0;
            for (size_t j = i; j < nums.size(); ++j) {
                sum += nums[j];
                expected += sum * static_cast<long long>(j - i + 1) < k;
            }
        }
        CHECK_EQ(solve(nums, k), expected);
    }
    CHECK_EQ(solve(vector<int>(100000, 100000), 1000000000000000LL), 5000049999LL);
    return test::finish("2302");
}
