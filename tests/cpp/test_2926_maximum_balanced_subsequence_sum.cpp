#include "test_util.h"

#include "../../C++/2926-maximum-balanced-subsequence-sum.cpp"

static long long brute(const vector<int>& nums) {
    long long best = LLONG_MIN;
    for (int mask = 1; mask < 1 << nums.size(); ++mask) {
        long long sum = 0;
        bool balanced = true;
        for (int i = 0, last = -1; i < static_cast<int>(nums.size()); ++i) {
            if (!(mask >> i & 1)) continue;
            balanced = balanced && (last < 0 || nums[i] - nums[last] >= i - last);
            sum += nums[i];
            last = i;
        }
        if (balanced) best = max(best, sum);
    }
    return best;
}

int main() {
    const auto solve = [](vector<int> nums) { return Solution().maxBalancedSubsequenceSum(nums); };
    CHECK_EQ(solve({3, 3, 5, 6}), 14LL);
    CHECK_EQ(solve({5, -1, -3, 8}), 13LL);
    CHECK_EQ(solve({-2, -1}), -1LL);
    CHECK_EQ(solve({-1000000000}), -1000000000LL);
    for (int round = 0; round < 1000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 9), -8, 12);
        CHECK_EQ(solve(nums), brute(nums));
    }
    vector<int> rising(100000);
    iota(rising.begin(), rising.end(), 1000000000 - 99999);
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(rising), 100000LL * 1000000000 - 99999LL * 100000 / 2);
    }), 200);
    return test::finish("2926");
}
