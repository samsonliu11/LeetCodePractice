#include "test_util.h"

#include "../../C++/3859-count-subarrays-with-k-distinct-integers.cpp"

static long long solve(vector<int> nums, int k, int m) {
    return Solution().countSubarrays(nums, k, m);
}

int main() {
    CHECK_EQ(solve({1, 2, 1, 2, 2}, 2, 2), 2LL);
    CHECK_EQ(solve({3, 1, 2, 4}, 2, 1), 3LL);
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(1, 16), k = test::rand_int(1, min(n, 4)), m = test::rand_int(1, min(n, 3));
        const auto nums = test::rand_ints(n, 1, test::rand_int(1, 5));
        long long expected = 0;
        for (int i = 0; i < n; ++i) {
            map<int, int> count;
            for (int j = i; j < n; ++j) {
                ++count[nums[j]];
                expected += static_cast<int>(count.size()) == k && all_of(count.begin(), count.end(), [&](const auto& c) { return c.second >= m; });
            }
        }
        CHECK_EQ(solve(nums, k, m), expected);
    }
    return test::finish("3859");
}
