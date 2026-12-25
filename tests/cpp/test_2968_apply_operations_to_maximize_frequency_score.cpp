#include "test_util.h"

#include "../../C++/2968-apply-operations-to-maximize-frequency-score.cpp"

static int solve(vector<int> nums, long long k) {
    return Solution().maxFrequencyScore(nums, k);
}

int main() {
    CHECK_EQ(solve({1, 2, 6, 4}, 3LL), 3);
    CHECK_EQ(solve({1, 4, 4, 2, 4}, 0LL), 3);
    for (int round = 0; round < 1000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 10), 1, 15);
        const long long k = test::rand_int(0, 30);
        int expected = 0;
        for (int goal = 1; goal <= 15; ++goal) {
            vector<int> costs;
            for (int x : nums) costs.push_back(abs(x - goal));
            sort(costs.begin(), costs.end());
            long long spent = 0;
            int count = 0;
            for (int cost : costs) {
                spent += cost;
                count += spent <= k;
            }
            expected = max(expected, count);
        }
        CHECK_EQ(solve(nums, k), expected);
    }
    return test::finish("2968");
}
