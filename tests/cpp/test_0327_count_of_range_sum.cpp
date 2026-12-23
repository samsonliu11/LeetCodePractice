#include "test_util.h"

#include "../../C++/0327-count-of-range-sum.cpp"

static int brute(const vector<int>& nums, int lower, int upper) {
    int count = 0;
    for (size_t i = 0; i < nums.size(); ++i) {
        long long sum = 0;
        for (size_t j = i; j < nums.size(); ++j) {
            sum += nums[j];
            count += lower <= sum && sum <= upper;
        }
    }
    return count;
}

int main() {
    const auto solve = [](vector<int> nums, int lower, int upper) {
        return Solution().countRangeSum(nums, lower, upper);
    };
    CHECK_EQ(solve({-2, 5, -1}, -2, 2), 3);
    CHECK_EQ(solve({0}, 0, 0), 1);
    const array<int, 6> extremes{INT_MIN, INT_MAX, INT_MIN + 1, 0, 1, -1};
    for (int round = 0; round < 3000; ++round) {
        vector<int> nums(test::rand_int(1, 15));
        for (int& num : nums) num = round % 3 ? test::rand_int(-5, 5) : extremes[test::rand_int(0, 5)];
        const int lower = test::rand_int(-8, 8), upper = test::rand_int(lower, 8);
        CHECK_EQ(solve(nums, lower, upper), brute(nums, lower, upper));
    }
    vector<int> large(100000, INT_MAX);
    const double ms = test::elapsed_ms([&] { CHECK_EQ(solve(large, -100000, 100000), 0); });
    CHECK_FAST(ms, 500);
    return test::finish("0327");
}
