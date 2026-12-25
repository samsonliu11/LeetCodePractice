#include "test_util.h"

#include "../../C++/3510-minimum-pair-removal-to-sort-array-ii.cpp"

static int solve(vector<int> nums) {
    return Solution().minimumPairRemoval(nums);
}

static int brute(vector<int> nums) {
    for (int merges = 0;; ++merges) {
        if (is_sorted(nums.begin(), nums.end())) return merges;
        size_t best = 0;
        for (size_t i = 1; i + 1 < nums.size(); ++i) {
            if (nums[i] + nums[i + 1] < nums[best] + nums[best + 1]) best = i;
        }
        nums[best] += nums[best + 1];
        nums.erase(nums.begin() + static_cast<long>(best) + 1);
    }
}

int main() {
    CHECK_EQ(solve({5, 2, 3, 1}), 2);
    CHECK_EQ(solve({1, 2, 2}), 0);
    for (int round = 0; round < 6000; ++round) {
        const int span = test::rand_int(1, 10);
        const auto nums = test::rand_ints(test::rand_int(1, 14), -span, span);
        CHECK_EQ(solve(nums), brute(nums));
    }
    vector<int> falling(100000);
    for (int i = 0; i < 100000; ++i) falling[i] = 1000000000 - i;
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(falling) > 0); }), 250);
    return test::finish("3510");
}
