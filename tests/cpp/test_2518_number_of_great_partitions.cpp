#include "test_util.h"

#include "../../C++/2518-number-of-great-partitions.cpp"

static int brute(const vector<int>& nums, long long k) {
    int great = 0;
    for (int mask = 0; mask < 1 << nums.size(); ++mask) {
        long long sums[2] = {0, 0};
        for (size_t i = 0; i < nums.size(); ++i) sums[mask >> i & 1] += nums[i];
        great += sums[0] >= k && sums[1] >= k;
    }
    return great;
}

int main() {
    const auto solve = [](vector<int> nums, int k) { return Solution().countPartitions(nums, k); };
    CHECK_EQ(solve({1, 2, 3, 4}, 4), 6);
    CHECK_EQ(solve({3, 3, 3}, 4), 0);
    CHECK_EQ(solve({6, 6}, 2), 2);
    for (int round = 0; round < 1000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 10), 1, 12);
        const int k = test::rand_int(1, 30);
        CHECK_EQ(solve(nums, k), brute(nums, k));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        const int count = solve(vector<int>(1000, 1000000000), 1000);
        long long expected = 1;
        for (int i = 0; i < 1000; ++i) expected = expected * 2 % 1000000007;
        CHECK_EQ(count, static_cast<int>(expected - 2));
        CHECK(solve(vector<int>(1000, 1), 1000) == 0);
    }), 100);
    return test::finish("2518");
}
