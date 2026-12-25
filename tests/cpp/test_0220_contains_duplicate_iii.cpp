#include "test_util.h"

#include "../../C++/0220-contains-duplicate-iii.cpp"

static bool brute(const vector<int>& nums, int index_diff, int value_diff) {
    const int n = nums.size();
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n && j - i <= index_diff; ++j) {
            if (abs(static_cast<long long>(nums[i]) - nums[j]) <= value_diff) return true;
        }
    }
    return false;
}

int main() {
    const auto solve = [](vector<int> nums, int indexDiff, int valueDiff) {
        return Solution().containsNearbyAlmostDuplicate(nums, indexDiff, valueDiff);
    };
    CHECK_EQ(solve({1, 2, 3, 1}, 3, 0), true);
    CHECK_EQ(solve({1, 5, 9, 1, 5, 9}, 2, 3), false);
    CHECK(!solve({-1000000000, 1000000000}, 1, 1000000000));
    CHECK(solve({-1, 1}, 2, 2));
    for (int round = 0; round < 3000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(2, 10), -40, 40);
        const int index_diff = test::rand_int(1, static_cast<int>(nums.size()));
        const int value_diff = test::rand_int(0, 8);
        CHECK_EQ(solve(nums, index_diff, value_diff), brute(nums, index_diff, value_diff));
    }
    vector<int> spread(100000);
    for (int i = 0; i < 100000; ++i) spread[i] = -1000000000 + 20000 * i;
    CHECK_FAST(test::elapsed_ms([&] { CHECK(!solve(spread, 100000, 19999)); }), 300);
    return test::finish("0220");
}
