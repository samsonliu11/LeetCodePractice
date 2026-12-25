#include "test_util.h"

#include "../../C++/3504-longest-palindrome-after-substring-concatenation-ii.cpp"

static int solve(string s, string t) {
    return Solution().longestPalindrome(s, t);
}

int main() {
    CHECK_EQ(solve("a", "a"), 2);
    CHECK_EQ(solve("abc", "def"), 1);
    CHECK_EQ(solve("b", "aaaa"), 4);
    CHECK_EQ(solve("abcde", "ecdba"), 5);
    for (int round = 0; round < 1500; ++round) {
        const string s = test::rand_string(test::rand_int(1, 7), "abc"), t = test::rand_string(test::rand_int(1, 7), "abc");
        int best = 0;
        for (size_t a = 0; a <= s.size(); ++a) {
            for (size_t b = 0; a + b <= s.size(); ++b) {
                for (size_t c = 0; c <= t.size(); ++c) {
                    for (size_t d = 0; c + d <= t.size(); ++d) {
                        const string joined = s.substr(a, b) + t.substr(c, d);
                        if (equal(joined.begin(), joined.end(), joined.rbegin())) best = max(best, static_cast<int>(b + d));
                    }
                }
            }
        }
        CHECK_EQ(solve(s, t), best);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(string(1000, 'a'), string(1000, 'a')), 2000); }), 50);
    return test::finish("3504");
}
