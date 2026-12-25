#include "test_util.h"

#include "../../C++/3077-maximum-strength-of-k-disjoint-subarrays.cpp"

static long long solve(vector<int> nums, int k) {
    return Solution().maximumStrength(nums, k);
}

static long long best(const vector<int>& nums, size_t from, int left, int k) {
    if (left == 0) return 0;
    long long result = LLONG_MIN / 2;
    const long long weight = (k - left) % 2 ? -left : left;
    for (size_t i = from; i < nums.size(); ++i) {
        long long sum = 0;
        for (size_t j = i; j < nums.size(); ++j) {
            sum += nums[j];
            result = max(result, weight * sum + best(nums, j + 1, left - 1, k));
        }
    }
    return result;
}

int main() {
    CHECK_EQ(solve({1, 2, 3, -1, 2}, 3), 22LL);
    CHECK_EQ(solve({12, -2, -2, -2, -2}, 5), 64LL);
    CHECK_EQ(solve({-1, -2, -3}, 1), -1LL);
    for (int round = 0; round < 400; ++round) {
        const int n = test::rand_int(1, 7), k = 2 * test::rand_int(0, (n - 1) / 2) + 1;
        const auto nums = test::rand_ints(n, -9, 9);
        CHECK_EQ(solve(nums, k), best(nums, 0, k, k));
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_ints(1001, -1000000000, 1000000000), 999) > 0); }), 100);
    CHECK_EQ(solve({1000000000, -1000000000, 1000000000}, 3), 6000000000LL);
    return test::finish("3077");
}
