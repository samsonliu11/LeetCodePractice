#include "test_util.h"

#include "../../C++/3287-find-the-maximum-sequence-value-of-array.cpp"

static int solve(vector<int> nums, int k) {
    return Solution().maxValue(nums, k);
}

int main() {
    CHECK_EQ(solve({2, 6, 7}, 1), 5);
    CHECK_EQ(solve({4, 2, 5, 6, 7}, 2), 2);
    for (int round = 0; round < 500; ++round) {
        const int n = test::rand_int(2, 10), k = test::rand_int(1, n / 2);
        const auto nums = test::rand_ints(n, 1, 127);
        int best = 0;
        for (int mask = 0; mask < 1 << n; ++mask) {
            if (__builtin_popcount(static_cast<unsigned>(mask)) != 2 * k) continue;
            int parts[2] = {0, 0}, seen = 0;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) parts[seen++ >= k] |= nums[i];
            }
            best = max(best, parts[0] ^ parts[1]);
        }
        CHECK_EQ(solve(nums, k), best);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_ints(400, 1, 127), 100) > 0); }), 250);
    return test::finish("3287");
}
