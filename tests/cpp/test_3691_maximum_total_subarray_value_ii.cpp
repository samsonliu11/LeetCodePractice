#include "test_util.h"

#include "../../C++/3691-maximum-total-subarray-value-ii.cpp"

static long long solve(vector<int> nums, int k) {
    return Solution().maxTotalValue(nums, k);
}

int main() {
    CHECK_EQ(solve({1, 3, 2}, 2), 4LL);
    CHECK_EQ(solve({4, 2, 5, 1}, 3), 12LL);
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(1, 10), k = test::rand_int(1, n * (n + 1) / 2);
        const auto nums = test::rand_ints(n, 0, 15);
        vector<int> values;
        for (int l = 0; l < n; ++l) {
            for (int r = l + 1; r <= n; ++r) {
                values.push_back(*max_element(nums.begin() + l, nums.begin() + r) -
                                 *min_element(nums.begin() + l, nums.begin() + r));
            }
        }
        sort(values.rbegin(), values.rend());
        CHECK_EQ(solve(nums, k), accumulate(values.begin(), values.begin() + k, 0LL));
    }
    vector<int> spikes(50000);
    for (int i = 0; i < 50000; ++i) spikes[i] = i % 2 * 1000000000;
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(spikes, 100000), 100000000000000LL); }), 200);
    return test::finish("3691");
}
