#include "test_util.h"

#include "../../C++/3261-count-substrings-that-satisfy-k-constraint-ii.cpp"

static vector<long long> solve(string s, int k, vector<vector<int>> queries) {
    return Solution().countKConstraintSubstrings(s, k, queries);
}

int main() {
    CHECK_EQ(solve("0001111", 2, {{0, 6}}), (vector<long long>{26LL}));
    CHECK_EQ(solve("010101", 1, {{0, 5}, {1, 4}, {2, 3}}), (vector<long long>{15LL, 9LL, 3LL}));
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(1, 12), k = test::rand_int(1, min(n, 4));
        const string s = test::rand_string(n, "01");
        vector<vector<int>> queries;
        vector<long long> expected;
        for (int l = 0; l < n; ++l) {
            for (int r = l; r < n; ++r) {
                long long total = 0;
                for (int i = l; i <= r; ++i) {
                    for (int j = i; j <= r; ++j) {
                        const auto ones = count(s.begin() + i, s.begin() + j + 1, '1');
                        total += min<long>(ones, j - i + 1 - ones) <= k;
                    }
                }
                queries.push_back({l, r});
                expected.push_back(total);
            }
        }
        CHECK_EQ(solve(s, k, queries), expected);
    }
    CHECK_EQ(solve(string(100000, '1'), 1, {{0, 99999}}), vector<long long>{5000050000LL});
    return test::finish("3261");
}
