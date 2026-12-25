#include "test_util.h"

#include "../../C++/2035-partition-array-into-two-arrays-to-minimize-sum-difference.cpp"

static int brute(const vector<int>& nums) {
    const int size = static_cast<int>(nums.size());
    int best = INT_MAX;
    for (int mask = 0; mask < 1 << size; ++mask) {
        if (__builtin_popcount(mask) != size / 2) continue;
        int difference = 0;
        for (int i = 0; i < size; ++i) difference += mask >> i & 1 ? nums[i] : -nums[i];
        best = min(best, abs(difference));
    }
    return best;
}

int main() {
    const auto solve = [](vector<int> nums) { return Solution().minimumDifference(nums); };
    CHECK_EQ(solve({3, 9, 7, 3}), 2);
    CHECK_EQ(solve({-36, 36}), 72);
    CHECK_EQ(solve({2, -1, 0, 4, -2, -9}), 0);
    for (int round = 0; round < 600; ++round) {
        const int top = round % 2 ? 20 : 10000000;
        const auto nums = test::rand_ints(2 * test::rand_int(1, 5), -top, top);
        CHECK_EQ(solve(nums), brute(nums));
    }
    const auto nums = test::rand_ints(30, -10000000, 10000000);
    CHECK_FAST(test::elapsed_ms([&] {
        solve(nums);
        CHECK_EQ(solve(vector<int>(30, 10000000)), 0);
    }), 300);
    return test::finish("2035");
}
