#include "test_util.h"

#include "../../C++/0730-count-different-palindromic-subsequences.cpp"

static int brute(const string& s) {
    set<string> palindromes;
    for (int mask = 1; mask < 1 << s.size(); ++mask) {
        string kept;
        for (size_t i = 0; i < s.size(); ++i)
            if (mask >> i & 1) kept += s[i];
        if (equal(kept.begin(), kept.end(), kept.rbegin())) palindromes.insert(kept);
    }
    return palindromes.size();
}

int main() {
    const auto solve = [](const string& s) { return Solution().countPalindromicSubsequences(s); };
    CHECK_EQ(solve("bccb"), 6);
    CHECK_EQ(solve("abcdabcdabcdabcdabcdabcdabcdabcddcbadcbadcbadcbadcbadcbadcbadcba"), 104860361);
    CHECK_EQ(solve("d"), 1);
    for (int round = 0; round < 800; ++round) {
        const auto s = test::rand_string(test::rand_int(1, 11), string("abcd").substr(0, test::rand_int(1, 4)));
        CHECK_EQ(solve(s), brute(s));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(string(1000, 'c')), 1000);
        solve(test::rand_string(1000, "abcd"));
    }), 50);
    return test::finish("0730");
}
