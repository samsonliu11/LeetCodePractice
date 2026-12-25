#include "test_util.h"

#include "../../C++/3448-count-substrings-divisible-by-last-digit.cpp"

static long long solve(string s) {
    return Solution().countSubstrings(s);
}

int main() {
    CHECK_EQ(solve("12936"), 11LL);
    CHECK_EQ(solve("5701283"), 18LL);
    CHECK_EQ(solve("1010101010"), 25LL);
    for (int round = 0; round < 800; ++round) {
        const string s = test::rand_string(test::rand_int(1, 14), "0123456789");
        long long expected = 0;
        for (size_t l = 0; l < s.size(); ++l) {
            long long x = 0;
            for (size_t r = l; r < s.size(); ++r) {
                x = 10 * x + s[r] - '0';
                expected += s[r] != '0' && x % (s[r] - '0') == 0;
            }
        }
        CHECK_EQ(solve(s), expected);
    }
    CHECK_EQ(solve(string(100000, '1')), 5000050000LL);
    return test::finish("3448");
}
