#include "test_util.h"

#include "../../C++/4073-count-good-strings.cpp"

static int solve(long long n) {
    return Solution().countGoodStrings(n);
}

static bool good(const string& s) {
    if (s.size() % 2 && s.find_first_not_of(s[0]) == string::npos) return true;
    for (size_t cut = 1; cut < s.size(); ++cut) {
        if (s[cut - 1] != s[cut] && good(s.substr(0, cut)) && good(s.substr(cut))) return true;
    }
    return false;
}

int main() {
    CHECK_EQ(solve(4LL), 6);
    CHECK_EQ(solve(3LL), 4);
    CHECK_EQ(solve(2LL), 2);
    for (int n = 1; n <= 12; ++n) {
        int expected = 0;
        for (int mask = 0; mask < 1 << n; ++mask) {
            string s;
            for (int i = 0; i < n; ++i) s += mask >> i & 1 ? 'a' : 'b';
            expected += good(s);
        }
        CHECK_EQ(solve(n), expected);
    }
    long long a = 0, b = 1;
    for (int n = 1; n <= 100000; ++n) {
        tie(a, b) = make_pair(b, (a + b) % 1000000007);
        if (n % 997 == 0) CHECK_EQ(solve(n), static_cast<int>(2 * a % 1000000007));
    }
    CHECK(solve(1000000000000000LL) >= 0);
    return test::finish("4073");
}
