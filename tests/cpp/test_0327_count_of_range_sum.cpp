#include "test_util.h"
#include "../../C++/0327-count-of-range-sum.cpp"

static int brute(const vector<int>& nums, int lower, int upper) {
    int count = 0;
    for (size_t i = 0; i < nums.size(); ++i) {
        long long s = 0;
        for (size_t j = i; j < nums.size(); ++j) {
            s += nums[j];
            count += s >= lower && s <= upper;
        }
    }
    return count;
}

int main() {
    {
        vector<int> nums = {-2, 5, -1};
        CHECK_EQ(Solution().countRangeSum(nums, -2, 2), 3);
    }
    {
        vector<int> nums = {0};
        CHECK_EQ(Solution().countRangeSum(nums, 0, 0), 1);
    }
    {
        vector<int> nums = {INT_MAX, INT_MIN, -1, 0};
        CHECK_EQ(Solution().countRangeSum(nums, -1, 0), 4);
    }
    {
        vector<int> nums = {INT_MAX, INT_MAX, INT_MAX};
        CHECK_EQ(Solution().countRangeSum(nums, -100000, 100000), 0);
    }

    for (int iter = 0; iter < 3000; ++iter) {
        vector<int> nums(test::rand_int(1, 40));
        for (int& x : nums) x = test::rand_int(-10, 10);
        const int lo = test::rand_int(-15, 15), hi = lo + test::rand_int(0, 10);
        CHECK_EQ(Solution().countRangeSum(nums, lo, hi), brute(nums, lo, hi));
    }

    vector<int> nums(100000);
    for (int& x : nums) x = test::rand_int(-3, 3);
    int out = 0;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 5; ++rep) out = Solution().countRangeSum(nums, -2, 2);
    });
    CHECK(out > 0);
    CHECK_FAST(ms, 1500.0);
    return test::finish("0327");
}
