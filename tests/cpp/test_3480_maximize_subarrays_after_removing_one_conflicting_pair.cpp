#include "test_util.h"

#include "../../C++/3480-maximize-subarrays-after-removing-one-conflicting-pair.cpp"

static long long solve(int n, vector<vector<int>> conflictingPairs) {
    return Solution().maxSubarrays(n, conflictingPairs);
}

int main() {
    CHECK_EQ(solve(4, {{2, 3}, {1, 4}}), 9LL);
    CHECK_EQ(solve(5, {{1, 2}, {2, 5}, {3, 5}}), 12LL);
    for (int round = 0; round < 1000; ++round) {
        const int n = test::rand_int(2, 9), m = test::rand_int(1, 2 * n);
        vector<vector<int>> pairs;
        for (int i = 0; i < m; ++i) {
            const int a = test::rand_int(1, n), b = test::rand_int(1, n - 1);
            pairs.push_back({a, b < a ? b : b + 1});
        }
        long long expected = 0;
        for (int gone = 0; gone < m; ++gone) {
            long long count = 0;
            for (int l = 1; l <= n; ++l) {
                for (int r = l; r <= n; ++r) {
                    bool good = true;
                    for (int i = 0; i < m; ++i) {
                        good = good && (i == gone || min(pairs[i][0], pairs[i][1]) < l || max(pairs[i][0], pairs[i][1]) > r);
                    }
                    count += good;
                }
            }
            expected = max(expected, count);
        }
        CHECK_EQ(solve(n, pairs), expected);
    }
    return test::finish("3480");
}
