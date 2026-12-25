#include "test_util.h"

#include "../../C++/3410-maximize-subarray-sum-after-removing-all-occurrences-of-one-element.cpp"

static long long solve(vector<int> nums) {
    return Solution().maxSubarraySum(nums);
}

int main() {
    CHECK_EQ(solve({-3, 2, -2, -1, 3, -2, 3}), 7LL);
    CHECK_EQ(solve({1, 2, 3, 4}), 10LL);
    for (int round = 0; round < 3000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 12), -5, round % 3 ? 4 : -1);
        long long expected = LLONG_MIN;
        auto options = set<int>(nums.begin(), nums.end());
        options.insert(99);
        for (int x : options) {
            vector<int> rest;
            for (int y : nums) {
                if (y != x) rest.push_back(y);
            }
            for (size_t i = 0; i < rest.size(); ++i) {
                long long sum = 0;
                for (size_t j = i; j < rest.size(); ++j) expected = max(expected, sum += rest[j]);
            }
        }
        CHECK_EQ(solve(nums), expected);
    }
    return test::finish("3410");
}
