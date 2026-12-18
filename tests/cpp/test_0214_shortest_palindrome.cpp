#include "test_util.h"
#include "../../C++/0214-shortest-palindrome.cpp"

static string brute(const string& s) {
    for (int len = s.size(); len >= 0; --len) {
        const string pre = s.substr(0, len);
        if (equal(pre.begin(), pre.end(), pre.rbegin())) {
            const string tail = s.substr(len);
            return string(tail.rbegin(), tail.rend()) + s;
        }
    }
    return s;
}

int main() {
    CHECK_EQ(Solution().shortestPalindrome("aacecaaa"), string("aaacecaaa"));
    CHECK_EQ(Solution().shortestPalindrome("abcd"), string("dcbabcd"));
    CHECK_EQ(Solution().shortestPalindrome(""), string(""));
    CHECK_EQ(Solution().shortestPalindrome("a"), string("a"));
    CHECK_EQ(Solution().shortestPalindrome("aba"), string("aba"));
    CHECK_EQ(Solution().shortestPalindrome("ab"), string("bab"));

    for (int iter = 0; iter < 20000; ++iter) {
        string s(test::rand_int(0, 12), ' ');
        for (char& c : s) c = "abc"[test::rand_int(0, 2)];
        CHECK_EQ(Solution().shortestPalindrome(s), brute(s));
    }

    string big(50000, 'a');
    big[25000] = 'b';
    string out;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 20; ++rep) out = Solution().shortestPalindrome(big);
    });
    CHECK_EQ((int)out.size(), 75000);
    CHECK_FAST(ms, 1000.0);
    return test::finish("0214");
}
