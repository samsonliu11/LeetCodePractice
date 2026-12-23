#include "test_util.h"

#include "../../C++/0805-split-array-with-same-average.cpp"

static bool brute(const vector<int>& nums) {
    const int n = static_cast<int>(nums.size());
    const int total = accumulate(nums.begin(), nums.end(), 0);
    for (int mask = 1; mask < (1 << n) - 1; ++mask) {
        int sum = 0;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) sum += nums[i];
        if (sum * n == total * __builtin_popcount(mask)) return true;
    }
    return false;
}

int main() {
    const auto solve = [](vector<int> nums) { return Solution().splitArraySameAverage(nums); };
    CHECK_EQ(solve({1, 2, 3, 4, 5, 6, 7, 8}), true);
    CHECK_EQ(solve({3, 1}), false);
    CHECK_EQ(solve({5}), false);
    CHECK_EQ(solve({0, 0}), true);
    for (int round = 0; round < 500; ++round) {
        vector<int> nums(test::rand_int(1, 10));
        const int limit = round % 2 ? 10000 : 20;
        for (int& num : nums) num = test::rand_int(0, limit);
        CHECK_EQ(solve(nums), brute(nums));
    }
    CHECK_EQ(solve(vector<int>(30, 10000)), true);
    vector<int> skewed(30, 0);
    skewed[17] = 10000;
    const double ms = test::elapsed_ms([&] { CHECK_EQ(solve(skewed), false); });
    CHECK_FAST(ms, 200);
    return test::finish("0805");
}
