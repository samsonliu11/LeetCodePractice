#include "test_util.h"

#include "../../C++/3777-minimum-deletions-to-make-alternating-substring.cpp"

static vector<int> solve(string s, vector<vector<int>> queries) {
    return Solution().minDeletions(s, queries);
}

int main() {
    CHECK_EQ(solve("ABA", {{2, 1, 2}, {1, 1}, {2, 0, 2}}), (vector<int>{0, 2}));
    CHECK_EQ(solve("ABB", {{2, 0, 2}, {1, 2}, {2, 0, 2}}), (vector<int>{1, 0}));
    CHECK_EQ(solve("BABA", {{2, 0, 3}, {1, 1}, {2, 1, 3}}), (vector<int>{0, 1}));
    for (int round = 0; round < 1000; ++round) {
        const int n = test::rand_int(1, 12);
        const string s = test::rand_string(n, "AB");
        string now = s;
        vector<vector<int>> queries;
        vector<int> expected;
        for (int i = 0; i < 15; ++i) {
            const int l = test::rand_int(0, n - 1), r = test::rand_int(l, n - 1);
            if (test::rand_int(0, 1)) {
                queries.push_back({1, l});
                now[l] = now[l] == 'A' ? 'B' : 'A';
                continue;
            }
            queries.push_back({2, l, r});
            string part = now.substr(l, r - l + 1);
            const auto size = static_cast<int>(part.size());
            part.erase(unique(part.begin(), part.end()), part.end());
            expected.push_back(size - static_cast<int>(part.size()));
        }
        CHECK_EQ(solve(s, queries), expected);
    }
    CHECK_EQ(solve(string(100000, 'A'), {{2, 0, 99999}}), vector<int>{99999});
    return test::finish("3777");
}
