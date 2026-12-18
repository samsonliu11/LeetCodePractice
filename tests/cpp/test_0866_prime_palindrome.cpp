#include "test_util.h"
#include "../../C++/0866-prime-palindrome.cpp"

static bool prime(int x) {
    if (x < 2) return false;
    for (int d = 2; d * d <= x; ++d)
        if (x % d == 0) return false;
    return true;
}

static bool pal(int x) {
    const string s = to_string(x);
    return equal(s.begin(), s.end(), s.rbegin());
}

static int brute(int n) {
    for (int x = n;; ++x)
        if (pal(x) && prime(x)) return x;
}

int main() {
    CHECK_EQ(Solution().primePalindrome(6), 7);
    CHECK_EQ(Solution().primePalindrome(8), 11);
    CHECK_EQ(Solution().primePalindrome(13), 101);
    CHECK_EQ(Solution().primePalindrome(1), 2);
    CHECK_EQ(Solution().primePalindrome(2), 2);
    CHECK_EQ(Solution().primePalindrome(11), 11);
    CHECK_EQ(Solution().primePalindrome(12), 101);

    for (int n = 1; n <= 20000; n += test::rand_int(1, 7)) CHECK_EQ(Solution().primePalindrome(n), brute(n));

    int a = 0, b = 0;
    const double ms = test::elapsed_ms([&] {
        a = Solution().primePalindrome(100000000);
        b = Solution().primePalindrome(9989900);
    });
    CHECK_EQ(a, 100030001);
    CHECK_EQ(b, 100030001);
    CHECK_FAST(ms, 1000.0);
    return test::finish("0866");
}
