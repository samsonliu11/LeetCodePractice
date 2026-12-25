#include "test_util.h"

#include "../../C++/3509-maximum-product-of-subsequences-with-an-alternating-sum-equal-to-k.cpp"

static int solve(vector<int> nums, int k, int limit) {
    return Solution().maxProduct(nums, k, limit);
}

int main() {
    CHECK_EQ(solve({1, 2, 3}, 2, 10), 6);
    CHECK_EQ(solve({0, 2, 3}, -5, 12), -1);
    CHECK_EQ(solve({2, 2, 3, 3}, 0, 9), 9);
    int possible = 0;
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 9), k = test::rand_int(-6, 12), limit = test::rand_int(1, round % 2 ? 40 : 5000);
        const auto nums = test::rand_ints(n, round % 3 ? 1 : 0, 12);
        long long best = -1;
        for (int mask = 1; mask < 1 << n; ++mask) {
            long long product = 1, sum = 0, sign = 1;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) product *= nums[i], sum += sign * nums[i], sign = -sign;
            }
            if (sum == k && product <= limit) best = max(best, product);
        }
        possible += best >= 0;
        CHECK_EQ(solve(nums, k, limit), static_cast<int>(best));
    }
    CHECK(possible > 500);
    vector<int> cycle(150);
    for (int i = 0; i < 150; ++i) cycle[i] = 1 + i % 12;
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(cycle, 5, 5000) > 0); }), 150);
    return test::finish("3509");
}
