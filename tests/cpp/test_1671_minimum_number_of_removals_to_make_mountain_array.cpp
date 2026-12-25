#include "test_util.h"

#include "../../C++/1671-minimum-number-of-removals-to-make-mountain-array.cpp"

static int brute(const vector<int>& nums) {
    const int n = static_cast<int>(nums.size());
    int longest = 0;
    for (int mask = 0; mask < 1 << n; ++mask) {
        vector<int> kept;
        for (int i = 0; i < n; ++i) {
            if (mask >> i & 1) kept.push_back(nums[i]);
        }
        const int m = static_cast<int>(kept.size());
        int i = 1;
        while (i < m && kept[i - 1] < kept[i]) ++i;
        const int peak = i;
        while (i < m && kept[i - 1] > kept[i]) ++i;
        if (m >= 3 && peak > 1 && peak < m && i == m) longest = max(longest, m);
    }
    return longest == 0 ? -1 : n - longest;
}

int main() {
    const auto solve = [](vector<int> nums) { return Solution().minimumMountainRemovals(nums); };
    CHECK_EQ(solve({1, 3, 1}), 0);
    CHECK_EQ(solve({2, 1, 1, 5, 6, 2, 3, 1}), 3);
    for (int round = 0; round < 800; ++round) {
        const auto nums = test::rand_ints(test::rand_int(3, 10), 1, 8);
        const int expected = brute(nums);
        if (expected >= 0) CHECK_EQ(solve(nums), expected);
    }
    vector<int> mountain(1000);
    for (int i = 0; i < 1000; ++i) mountain[i] = 1000 - 2 * abs(i - 499);
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(mountain), 0); }), 20);
    return test::finish("1671");
}
