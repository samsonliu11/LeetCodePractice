#include "test_util.h"

#include "../../C++/3636-threshold-majority-queries.cpp"

static vector<int> solve(vector<int> nums, vector<vector<int>> queries) {
    return Solution().subarrayMajority(nums, queries);
}

int main() {
    CHECK_EQ(solve({1, 1, 2, 2, 1, 1}, {{0, 5, 4}, {0, 3, 3}, {2, 3, 2}}), (vector<int>{1, -1, 2}));
    CHECK_EQ(solve({3, 2, 3, 2, 3, 2, 3}, {{0, 6, 4}, {1, 5, 2}, {2, 4, 1}, {3, 3, 1}}), (vector<int>{3, 2, 3, 2}));
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(1, 20);
        const auto nums = test::rand_ints(n, 1, test::rand_int(1, 6));
        vector<vector<int>> queries;
        vector<int> expected;
        for (int i = test::rand_int(1, 30); i > 0; --i) {
            const int l = test::rand_int(0, n - 1), r = test::rand_int(l, n - 1);
            const int need = test::rand_int(1, r - l + 1);
            map<int, int> count;
            for (int j = l; j <= r; ++j) ++count[nums[j]];
            int best = -1, times = need - 1;
            for (const auto& [value, seen] : count) {
                if (seen > times) best = value, times = seen;
            }
            queries.push_back({l, r, need});
            expected.push_back(best);
        }
        CHECK_EQ(solve(nums, queries), expected);
    }
    vector<vector<int>> queries;
    for (int i = 0; i < 50000; ++i) {
        const int l = test::rand_int(0, 9999);
        queries.push_back({l, test::rand_int(l, 9999), 1});
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(test::rand_ints(10000, 1, 100), queries).size() == 50000);
    }), 300);
    return test::finish("3636");
}
