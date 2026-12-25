#include "test_util.h"

#include "../../C++/3260-find-the-largest-palindrome-divisible-by-k.cpp"

static string solve(int n, int k) {
    return Solution().largestPalindrome(n, k);
}

int main() {
    CHECK_EQ(solve(3, 5), "595");
    CHECK_EQ(solve(1, 4), "8");
    CHECK_EQ(solve(5, 6), "89898");
    for (int n = 1; n <= 7; ++n) {
        for (int k = 1; k <= 9; ++k) {
            int x = 1;
            for (int i = 0; i < n; ++i) x *= 10;
            for (--x;; --x) {
                const string s = to_string(x);
                if (x % k == 0 && equal(s.begin(), s.end(), s.rbegin())) break;
            }
            CHECK_EQ(solve(n, k), to_string(x));
        }
    }
    for (int k = 1; k <= 9; ++k) {
        const string s = solve(99999, k);
        int rest = 0;
        for (char c : s) rest = (rest * 10 + c - '0') % k;
        CHECK(rest == 0 && equal(s.begin(), s.end(), s.rbegin()) && s[0] != '0');
    }
    return test::finish("3260");
}
