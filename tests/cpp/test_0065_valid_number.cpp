#include "test_util.h"

#include "../../C++/0065-valid-number.cpp"

#include <regex>

static bool brute(const string& s) {
    static const regex number("[+-]?(\\d+|\\d+\\.|\\d+\\.\\d+|\\.\\d+)([eE][+-]?\\d+)?");
    return regex_match(s, number);
}

int main() {
    const auto solve = [](string s) { return Solution().isNumber(s); };
    CHECK_EQ(solve("0"), true);
    CHECK_EQ(solve("e"), false);
    CHECK_EQ(solve("."), false);
    for (const char* s : {"2", "0089", "-0.1", "+3.14", "4.", "-.9", "2e10", "-90E3", "3e+7", "+6e-1",
                          "53.5e93", "-123.456e789"}) {
        CHECK(solve(s));
    }
    for (const char* s : {"abc", "1a", "1e", "e3", "99e2.5", "--6", "-+3", "95a54e53", "+.", "."}) {
        CHECK(!solve(s));
    }
    for (int round = 0; round < 20000; ++round) {
        const auto s = test::rand_string(test::rand_int(1, 8), round % 2 ? "01.e-" : "123456789.eE+-a");
        CHECK_EQ(solve(s), brute(s));
    }
    return test::finish("0065");
}
