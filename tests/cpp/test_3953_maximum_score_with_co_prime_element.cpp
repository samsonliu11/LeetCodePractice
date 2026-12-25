#include "test_util.h"

#include "../../C++/3953-maximum-score-with-co-prime-element.cpp"

static int solve(vector<int> nums, int maxVal) {
    return Solution().maxScore(nums, maxVal);
}

int main() {
    CHECK_EQ(solve({3, 4, 6}, 5), 4);
    CHECK_EQ(solve({1, 2, 3}, 4), 3);
    CHECK_EQ(solve({2, 2}, 1), 1);
    for (int round = 0; round < 2000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 7), 1, 20);
        const int limit = test::rand_int(1, 20);
        int expected = INT_MIN;
        for (size_t i = 0; i < nums.size(); ++i) {
            for (int value = 1; value <= 20; ++value) {
                if (value != nums[i] && value > limit) continue;
                int cost = value != nums[i];
                for (size_t j = 0; j < nums.size(); ++j) cost += j != i && gcd(nums[j], value) > 1;
                expected = max(expected, value - cost);
            }
        }
        CHECK_EQ(solve(nums, limit), expected);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_ints(100000, 1, 100000), 100000) > 0); }), 100);
    return test::finish("3953");
}
