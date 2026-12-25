#include "test_util.h"

#include "../../C++/3569-maximize-count-of-distinct-primes-after-split.cpp"

static vector<int> solve(vector<int> nums, vector<vector<int>> queries) {
    return Solution().maximumCount(nums, queries);
}

int main() {
    CHECK_EQ(solve({2, 1, 3, 1, 2}, {{1, 2}, {3, 3}}), (vector<int>{3, 4}));
    CHECK_EQ(solve({2, 1, 4}, {{0, 1}}), (vector<int>{0}));
    const auto prime = [](int x) {
        for (int d = 2; d * d <= x; ++d) {
            if (x % d == 0) return false;
        }
        return x > 1;
    };
    for (int round = 0; round < 500; ++round) {
        const int n = test::rand_int(2, 10);
        const auto nums = test::rand_ints(n, 1, 12);
        auto now = nums;
        vector<vector<int>> queries;
        vector<int> expected;
        for (int i = 0; i < 12; ++i) {
            queries.push_back({test::rand_int(0, n - 1), test::rand_int(1, 12)});
            now[queries.back()[0]] = queries.back()[1];
            int best = 0;
            for (int k = 1; k < n; ++k) {
                set<int> left, right;
                for (int j = 0; j < n; ++j) {
                    if (prime(now[j])) (j < k ? left : right).insert(now[j]);
                }
                best = max(best, static_cast<int>(left.size() + right.size()));
            }
            expected.push_back(best);
        }
        CHECK_EQ(solve(nums, queries), expected);
    }
    vector<vector<int>> queries;
    for (int i = 0; i < 50000; ++i) queries.push_back({test::rand_int(0, 49999), i % 2 ? 2 : 99991});
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(vector<int>(50000, 3), queries).back() == 6);
    }), 400);
    return test::finish("3569");
}
