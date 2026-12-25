#include "test_util.h"

#include "../../C++/3320-count-the-number-of-winning-sequences.cpp"

static int solve(string s) {
    return Solution().countWinningSequences(s);
}

static int brute(const string& s, size_t i, char last, int lead) {
    if (i == s.size()) return lead > 0;
    int total = 0;
    for (char c : string("FWE")) {
        if (c == last) continue;
        const string pair{c, s[i]};
        const int gain = c == s[i] ? 0 : pair == "FE" || pair == "WF" || pair == "EW" ? 1 : -1;
        total += brute(s, i + 1, c, lead + gain);
    }
    return total;
}

int main() {
    CHECK_EQ(solve("FFF"), 3);
    CHECK_EQ(solve("FWEFW"), 18);
    for (int round = 0; round < 200; ++round) {
        const string s = test::rand_string(test::rand_int(1, 9), "FWE");
        CHECK_EQ(solve(s), brute(s, 0, '?', 0));
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(string(1000, 'F')) > 0); }), 60);
    return test::finish("3320");
}
