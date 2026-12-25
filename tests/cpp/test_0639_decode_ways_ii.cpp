#include "test_util.h"

#include "../../C++/0639-decode-ways-ii.cpp"

static int plain(const string& s, size_t at) {
    if (at == s.size()) return 1;
    if (s[at] == '0') return 0;
    int ways = plain(s, at + 1);
    if (at + 1 < s.size() && stoi(s.substr(at, 2)) <= 26) ways += plain(s, at + 2);
    return ways;
}

// Replaces every star in all nine ways.
static int brute(string s) {
    const size_t star = s.find('*');
    if (star == string::npos) return plain(s, 0);
    int ways = 0;
    for (char digit = '1'; digit <= '9'; ++digit) {
        s[star] = digit;
        ways += brute(s);
    }
    return ways;
}

int main() {
    const auto solve = [](string s) { return Solution().numDecodings(s); };
    CHECK_EQ(solve("*"), 9);
    CHECK_EQ(solve("1*"), 18);
    CHECK_EQ(solve("2*"), 15);
    for (int round = 0; round < 1500; ++round) {
        auto s = test::rand_string(test::rand_int(1, 9), "01234567891212");
        for (int star = 0; star < 3; ++star) s[test::rand_int(0, static_cast<int>(s.size()) - 1)] = '*';
        CHECK_EQ(solve(s), brute(s));
        const auto digits = test::rand_string(test::rand_int(1, 12), "012367");
        CHECK_EQ(solve(digits), brute(digits));
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(string(100000, '*')) >= 0); }), 50);
    return test::finish("0639");
}
