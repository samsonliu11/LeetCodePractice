#include "test_util.h"

#include "../../C++/2681-power-of-heroes.cpp"

static int solve(vector<int> nums) {
    return Solution().sumOfPower(nums);
}

int main() {
    CHECK_EQ(solve({2, 1, 4}), 141);
    CHECK_EQ(solve({1, 1, 1}), 7);
    for (int round = 0; round < 400; ++round) {
        const int n = test::rand_int(1, 9);
        const auto nums = test::rand_ints(n, 1, round % 2 ? 20 : 1000000000);
        long long expected = 0;
        for (int mask = 1; mask < 1 << n; ++mask) {
            long long low = LLONG_MAX, high = 0;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) low = min<long long>(low, nums[i]), high = max<long long>(high, nums[i]);
            }
            expected = (expected + high * high % 1000000007 * low) % 1000000007;
        }
        CHECK_EQ(solve(nums), static_cast<int>(expected));
    }
    return test::finish("2681");
}
