#include "test_util.h"

#include "../../C++/0010-regular-expression-matching.cpp"

static bool brute(const string& s, const string& p) {
    if (p.empty()) return s.empty();
    const bool first = !s.empty() && (p[0] == '.' || p[0] == s[0]);
    if (p.size() > 1 && p[1] == '*') return brute(s, p.substr(2)) || (first && brute(s.substr(1), p));
    return first && brute(s.substr(1), p.substr(1));
}

int main() {
    Solution solution;
    CHECK_EQ(solution.isMatch("aa", "a"), false);
    CHECK_EQ(solution.isMatch("aa", "a*"), true);
    CHECK_EQ(solution.isMatch("ab", ".*"), true);
    CHECK_EQ(solution.isMatch("aab", "c*a*b"), true);
    CHECK_EQ(solution.isMatch("ab", ".*c"), false);
    for (int round = 0; round < 20000; ++round) {
        string s, p;
        for (int i = test::rand_int(1, 7); i > 0; --i) s += static_cast<char>('a' + test::rand_int(0, 1));
        for (int i = test::rand_int(1, 5); i > 0; --i) {
            p += "ab."[test::rand_int(0, 2)];
            if (test::rand_int(0, 1)) p += '*';
        }
        CHECK_EQ(solution.isMatch(s, p), brute(s, p));
    }
    CHECK_EQ(solution.isMatch(string(19, 'a') + "b", "a*a*a*a*a*a*a*a*a*a*"), false);
    return test::finish("0010");
}
