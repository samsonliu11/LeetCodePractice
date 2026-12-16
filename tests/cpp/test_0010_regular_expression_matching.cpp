#include "test_util.h"
#include "../../C++/0010-regular-expression-matching.cpp"

// Plain recursive backtracking reference.
static bool brute_match(const char* s, const char* p) {
    if (!*p) return !*s;
    const bool first = *s && (*p == *s || *p == '.');
    if (p[1] == '*') return brute_match(s, p + 2) || (first && brute_match(s + 1, p));
    return first && brute_match(s + 1, p + 1);
}

static string random_pattern() {
    static const vector<string> tokens = {"a", "b", ".", "a*", "b*", ".*"};
    string p;
    const int pieces = test::rand_int(1, 8);
    for (int i = 0; i < pieces; ++i) {
        const string& token = tokens[test::rand_int(0, tokens.size() - 1)];
        if (p.size() + token.size() > 20) break;
        p += token;
    }
    return p;
}

int main() {
    CHECK_EQ(Solution().isMatch("aa", "a"), false);
    CHECK_EQ(Solution().isMatch("aa", "a*"), true);
    CHECK_EQ(Solution().isMatch("ab", ".*"), true);

    CHECK_EQ(Solution().isMatch("aab", "c*a*b"), true);
    CHECK_EQ(Solution().isMatch("mississippi", "mis*is*p*."), false);
    CHECK_EQ(Solution().isMatch("mississippi", "mis*is*ip*."), true);
    CHECK_EQ(Solution().isMatch("a", "ab*"), true);
    CHECK_EQ(Solution().isMatch("ab", ".*c"), false);
    CHECK_EQ(Solution().isMatch("aaa", "a*a"), true);
    CHECK_EQ(Solution().isMatch("a", ".*..a*"), false);
    CHECK_EQ(Solution().isMatch("a", "a*a*a*a*"), true);
    CHECK_EQ(Solution().isMatch("abcd", "d*"), false);

    for (int iter = 0; iter < 20000; ++iter) {
        string s(test::rand_int(1, 8), ' ');
        for (char& c : s) c = "ab"[test::rand_int(0, 1)];
        const string p = random_pattern();
        CHECK_EQ(Solution().isMatch(s, p), brute_match(s.c_str(), p.c_str()));
    }

    const string s(20, 'a');
    CHECK_EQ(Solution().isMatch(s, "a*a*a*a*a*a*a*a*a*b"), false);
    CHECK_EQ(Solution().isMatch(s, ".*.*.*.*.*.*.*.*.*.*"), true);
    CHECK_EQ(Solution().isMatch(s, string(20, '.')), true);

    return test::finish("0010");
}
