#include "test_util.h"

#include "../../C++/2386-find-the-k-sum-of-an-array.cpp"

int main() {
    const auto solve = [](vector<int> nums, int k) { return Solution().kSum(nums, k); };
    CHECK_EQ(solve({2, 4, -2}, 5), 2LL);
    CHECK_EQ(solve({1, -2, 3, 4, -10, 12}, 16), 10LL);
    CHECK_EQ(solve({-5}, 1), 0LL);
    CHECK_EQ(solve({-5}, 2), -5LL);
    for (int round = 0; round < 600; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 9), round % 2 ? -4 : -1000000000, round % 2 ? 4 : 1000000000);
        vector<long long> sums;
        for (int mask = 0; mask < 1 << nums.size(); ++mask) {
            long long sum = 0;
            for (size_t i = 0; i < nums.size(); ++i) sum += mask >> i & 1 ? nums[i] : 0;
            sums.push_back(sum);
        }
        sort(sums.rbegin(), sums.rend());
        for (size_t k = 1; k <= sums.size(); k += test::rand_int(1, 20)) CHECK_EQ(solve(nums, k), sums[k - 1]);
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<int>(100000, 1000000000), 2000), 99999000000000LL);
    }), 100);
    return test::finish("2386");
}
