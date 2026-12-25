#include "test_util.h"

#include "../../C++/3901-good-subsequence-queries.cpp"

static int solve(vector<int> nums, int p, vector<vector<int>> queries) {
    return Solution().countGoodSubseq(nums, p, queries);
}

int main() {
    CHECK_EQ(solve({4, 8, 12, 16}, 2, {{0, 3}, {2, 6}}), 1);
    CHECK_EQ(solve({4, 5, 7, 8}, 3, {{0, 6}, {1, 9}, {2, 3}}), 2);
    CHECK_EQ(solve({5, 7, 9}, 2, {{1, 4}, {2, 8}}), 0);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(2, 9), p = test::rand_int(1, 3);
        const vector<int> pool{1, 2, 3, 6, 10, 15, 30, 42, 70, 105, 210, 330, 462, 770, 1155, 7};
        const auto pick = [&] { return pool[test::rand_int(0, 15)] * (test::rand_int(0, 5) ? p : 1); };
        vector<int> nums(n);
        for (int& value : nums) value = pick();
        auto now = nums;
        vector<vector<int>> queries;
        int expected = 0;
        for (int i = 0; i < 5; ++i) {
            queries.push_back({test::rand_int(0, n - 1), pick()});
            now[queries.back()[0]] = queries.back()[1];
            bool found = false;
            for (int mask = 1; mask + 1 < 1 << n; ++mask) {
                int g = 0;
                for (int j = 0; j < n; ++j) g = mask >> j & 1 ? gcd(g, now[j]) : g;
                found = found || g == p;
            }
            expected += found;
        }
        CHECK_EQ(solve(nums, p, queries), expected);
    }
    // Each element misses exactly one of six primes, so none can be spared.
    CHECK_EQ(solve({15015, 10010, 6006, 4290, 2730, 2310}, 1, {{0, 15015}}), 0);
    vector<vector<int>> queries(50000, {7, 48048});
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(vector<int>(50000, 48048), 48048, queries), 50000); }), 150);
    return test::finish("3901");
}
