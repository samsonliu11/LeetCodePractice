#include "test_util.h"

#include "../../C++/0044-wildcard-matching.cpp"

static bool brute(const string& s, const string& p) {
    if (p.empty()) return s.empty();
    if (p[0] == '*') return brute(s, p.substr(1)) || (!s.empty() && brute(s.substr(1), p));
    return !s.empty() && (p[0] == '?' || p[0] == s[0]) && brute(s.substr(1), p.substr(1));
}

int main() {
    Solution solution;
    CHECK_EQ(solution.isMatch("aa", "a"), false);
    CHECK_EQ(solution.isMatch("aa", "*"), true);
    CHECK_EQ(solution.isMatch("cb", "?a"), false);
    CHECK_EQ(solution.isMatch("", ""), true);
    CHECK_EQ(solution.isMatch("", "***"), true);
    CHECK_EQ(solution.isMatch("", "?"), false);
    CHECK_EQ(solution.isMatch("a", ""), false);
    for (int round = 0; round < 20000; ++round) {
        string s, p;
        for (int i = test::rand_int(0, 7); i > 0; --i) s += static_cast<char>('a' + test::rand_int(0, 1));
        for (int i = test::rand_int(0, 6); i > 0; --i) p += "ab?*"[test::rand_int(0, 3)];
        CHECK_EQ(solution.isMatch(s, p), brute(s, p));
    }
    const double ms = test::elapsed_ms([&] {
        CHECK_EQ(solution.isMatch(string(2000, 'a'), "*" + string(999, 'a') + "b"), false);
        CHECK_EQ(solution.isMatch(string(2000, 'a'), "*" + string(1000, 'a') + "*"), true);
    });
    CHECK_FAST(ms, 200);
    return test::finish("0044");
}
