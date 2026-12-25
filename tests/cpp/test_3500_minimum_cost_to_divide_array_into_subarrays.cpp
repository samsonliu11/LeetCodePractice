#include "test_util.h"

#include "../../C++/3500-minimum-cost-to-divide-array-into-subarrays.cpp"

static long long solve(vector<int> nums, vector<int> cost, int k) {
    return Solution().minimumCost(nums, cost, k);
}

int main() {
    CHECK_EQ(solve({3, 1, 4}, {4, 6, 6}, 1), 110LL);
    CHECK_EQ(solve({4, 8, 5, 1, 14, 2, 2, 12, 1}, {7, 2, 8, 4, 2, 2, 1, 1, 2}, 7), 985LL);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 9), k = test::rand_int(1, 30);
        const auto nums = test::rand_ints(n, 1, 12), cost = test::rand_ints(n, 1, 12);
        long long best = LLONG_MAX;
        for (int mask = 0; mask < 1 << (n - 1); ++mask) {
            long long total = 0, sum = 0, part = 0, index = 1;
            for (int i = 0; i < n; ++i) {
                sum += nums[i];
                part += cost[i];
                if (i == n - 1 || mask >> i & 1) total += (sum + k * index++) * part, part = 0;
            }
            best = min(best, total);
        }
        CHECK_EQ(solve(nums, cost, k), best);
    }
    return test::finish("3500");
}
