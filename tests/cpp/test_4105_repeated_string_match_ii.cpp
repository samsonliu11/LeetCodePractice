#include "test_util.h"

#include "../../C++/4105-repeated-string-match-ii.cpp"

static bool solve(string a, string b, int x, int y) {
    return Solution().repeatedStringMatch(a, b, x, y);
}

int main() {
    CHECK_EQ(solve("ab", "abab", 2, 1), true);
    CHECK_EQ(solve("abc", "bc", 2, 3), false);
    CHECK_EQ(solve("abcd", "cdab", 2, 1), true);
    int matches = 0;
    for (int round = 0; round < 5000; ++round) {
        const string a = test::rand_string(test::rand_int(1, 5), "ab"), b = test::rand_string(test::rand_int(1, 5), "ab");
        const int x = test::rand_int(1, 6), y = test::rand_int(1, 4);
        string text, part;
        for (int i = 0; i < x; ++i) text += a;
        for (int i = 0; i < y; ++i) part += b;
        const bool expected = text.find(part) != string::npos;
        matches += expected;
        CHECK_EQ(solve(a, b, x, y), expected);
    }
    CHECK(matches > 500);
    CHECK_EQ(solve(string(99, 'a'), string(100, 'a'), 1000000000, 990000000), true);
    CHECK_EQ(solve(string(99, 'a'), string(100, 'a'), 1000000000, 990000001), false);
    return test::finish("4105");
}
