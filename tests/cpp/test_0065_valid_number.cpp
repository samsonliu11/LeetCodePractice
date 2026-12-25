#include "test_util.h"

#include "../../C++/0065-valid-number.cpp"

// Table-driven automaton; columns are digit, sign, dot, exponent and -1 rejects.
static bool brute(const string& s) {
    static const int next[8][4] = {
        {2, 1, 3, -1},    // start
        {2, -1, 3, -1},   // sign
        {2, -1, 4, 5},    // integer digits
        {4, -1, -1, -1},  // dot without integer digits
        {4, -1, -1, 5},   // dot after digits, or fraction digits
        {7, 6, -1, -1},   // exponent mark
        {7, -1, -1, -1},  // exponent sign
        {7, -1, -1, -1},  // exponent digits
    };
    int state = 0;
    for (const char c : s) {
        const size_t kind = string("0123456789+-.eE").find(c);
        if (kind == string::npos) return false;
        state = next[state][kind < 10 ? 0 : kind < 12 ? 1 : kind == 12 ? 2 : 3];
        if (state < 0) return false;
    }
    return state == 2 || state == 4 || state == 7;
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
