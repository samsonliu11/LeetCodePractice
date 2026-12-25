#include "test_util.h"

#include "../../C++/0995-minimum-number-of-k-consecutive-bit-flips.cpp"

static int brute(const vector<int>& nums, int k) {
    const int n = static_cast<int>(nums.size());
    int start = 0;
    for (int i = 0; i < n; ++i) start |= nums[i] << i;
    vector<int> dist(1 << n, -1), order{start};
    dist[start] = 0;
    for (size_t at = 0; at < order.size(); ++at) {
        for (int i = 0; i + k <= n; ++i) {
            const int to = order[at] ^ (((1 << k) - 1) << i);
            if (dist[to] >= 0) continue;
            dist[to] = dist[order[at]] + 1;
            order.push_back(to);
        }
    }
    return dist.back();
}

int main() {
    const auto solve = [](vector<int> nums, int k) { return Solution().minKBitFlips(nums, k); };
    CHECK_EQ(solve({0, 1, 0}, 1), 2);
    CHECK_EQ(solve({1, 1, 0}, 2), -1);
    CHECK_EQ(solve({0, 0, 0, 1, 0, 1, 1, 0}, 3), 3);
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(1, 9);
        const auto nums = test::rand_ints(n, 0, 1);
        const int k = test::rand_int(1, n);
        CHECK_EQ(solve(nums, k), brute(nums, k));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<int>(100000, 0), 50000), 2);
        CHECK_EQ(solve(vector<int>(100000, 0), 1), 100000);
        CHECK_EQ(solve(vector<int>(100000, 0), 99999), -1);
    }), 50);
    return test::finish("0995");
}
