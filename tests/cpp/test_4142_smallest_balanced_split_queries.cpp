#include "test_util.h"

#include "../../C++/4142-smallest-balanced-split-queries.cpp"

static vector<int> solve(string s, vector<string> queries) {
    return Solution().balancedSplits(s, queries);
}

int main() {
    CHECK_EQ(solve("abcba", {"ac", "aa", "bb", "yz"}), (vector<int>{-1, 0, 1, 0}));
    CHECK_EQ(solve("aabbc", {"ac", "ab", "cc", "dz"}), (vector<int>{2, 1, -1, 0}));
    CHECK_EQ(solve("ab", {"ab", "aa", "yz"}), (vector<int>{0, -1, 0}));
    vector<string> queries;
    for (char c = 'a'; c <= 'f'; ++c) {
        for (char d = c; d <= 'f'; ++d) queries.push_back({c, d});
    }
    for (int round = 0; round < 1500; ++round) {
        const string s = test::rand_string(test::rand_int(2, 14), round % 2 ? "abcde" : "ab");
        vector<int> expected;
        for (const string& query : queries) {
            int found = -1;
            for (size_t i = 0; i + 1 < s.size() && found < 0; ++i) {
                set<char> left, right;
                for (size_t j = 0; j < s.size(); ++j) {
                    if (query[0] <= s[j] && s[j] <= query[1]) (j <= i ? left : right).insert(s[j]);
                }
                if (left.size() == right.size()) found = static_cast<int>(i);
            }
            expected.push_back(found);
        }
        CHECK_EQ(solve(s, queries), expected);
    }
    const string s = string(99998, 'a') + "zz";
    CHECK_EQ(solve(s, {"az", "zz", "aa"}), (vector<int>{99997, 99998, 0}));
    return test::finish("4142");
}
