#include "test_util.h"

#include "../../C++/2407-longest-increasing-subsequence-ii.cpp"

static int brute(const vector<int>& nums, int k) {
    vector<int> best(nums.size(), 1);
    for (size_t i = 0; i < nums.size(); ++i)
        for (size_t j = 0; j < i; ++j)
            if (nums[j] < nums[i] && nums[i] - nums[j] <= k) best[i] = max(best[i], best[j] + 1);
    return *max_element(best.begin(), best.end());
}

int main() {
    const auto solve = [](vector<int> nums, int k) { return Solution().lengthOfLIS(nums, k); };
    CHECK_EQ(solve({4, 2, 1, 4, 3, 4, 5, 8, 15}, 3), 5);
    CHECK_EQ(solve({7, 4, 5, 1, 8, 12, 4, 7}, 5), 4);
    CHECK_EQ(solve({1, 5}, 1), 1);
    CHECK_EQ(solve({100000}, 100000), 1);
    for (int round = 0; round < 3000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 40), 1, test::rand_int(1, 50));
        const int k = test::rand_int(1, 55);
        CHECK_EQ(solve(nums, k), brute(nums, k));
    }
    vector<int> ascending(100000);
    iota(ascending.begin(), ascending.end(), 1);
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(ascending, 1), 100000);
        CHECK_EQ(solve(ascending, 100000), 100000);
    }), 200);
    return test::finish("2407");
}
