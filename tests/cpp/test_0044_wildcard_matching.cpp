#include "test_util.h"
#include "../../C++/0044-wildcard-matching.cpp"

static bool brute(const string& s, const string& p, size_t i = 0, size_t j = 0) {
    if (j == p.size()) return i == s.size();
    if (p[j] == '*') {
        for (size_t k = i; k <= s.size(); ++k)
            if (brute(s, p, k, j + 1)) return true;
        return false;
    }
    return i < s.size() && (p[j] == '?' || p[j] == s[i]) && brute(s, p, i + 1, j + 1);
}

int main() {
    CHECK_EQ(Solution().isMatch("aa", "a"), false);
    CHECK_EQ(Solution().isMatch("aa", "*"), true);
    CHECK_EQ(Solution().isMatch("cb", "?a"), false);

    CHECK_EQ(Solution().isMatch("", ""), true);
    CHECK_EQ(Solution().isMatch("", "***"), true);
    CHECK_EQ(Solution().isMatch("", "?"), false);
    CHECK_EQ(Solution().isMatch("a", ""), false);
    CHECK_EQ(Solution().isMatch("adceb", "*a*b"), true);
    CHECK_EQ(Solution().isMatch("acdcb", "a*c?b"), false);
    CHECK_EQ(Solution().isMatch("abcabczzzde", "*abc???de*"), true);

    for (int iter = 0; iter < 20000; ++iter) {
        string s(test::rand_int(0, 8), ' ');
        for (char& c : s) c = "ab"[test::rand_int(0, 1)];
        string p(test::rand_int(0, 7), ' ');
        for (char& c : p) c = "ab?*"[test::rand_int(0, 3)];
        CHECK_EQ(Solution().isMatch(s, p), brute(s, p));
    }

    const string s(2000, 'a');
    string p;
    for (int i = 0; i < 666; ++i) p += "*a";
    p += "b";
    bool slow = true, fast = false;
    const double ms = test::elapsed_ms([&] {
        slow = Solution().isMatch(s, p);
        fast = Solution().isMatch(s, "*" + string(1998, '?') + "*a");
    });
    CHECK_EQ(slow, false);
    CHECK_EQ(fast, true);
    CHECK_FAST(ms, 2000);

    return test::finish("0044");
}
