#include "test_util.h"

#include "../../C++/2430-maximum-deletions-on-a-string.cpp"

static int solve(string s) {
    return Solution().deleteString(s);
}

static int brute(const string& s) {
    int best = 1;
    for (size_t half = 1; 2 * half <= s.size(); ++half) {
        if (s.compare(0, half, s, half, half) == 0) best = max(best, 1 + brute(s.substr(half)));
    }
    return best;
}

int main() {
    CHECK_EQ(solve("abcabcdabc"), 2);
    CHECK_EQ(solve("aaabaab"), 4);
    CHECK_EQ(solve("aaaaa"), 5);
    for (int round = 0; round < 2000; ++round) {
        const string s = test::rand_string(test::rand_int(1, 14), round % 2 ? "ab" : "aaab");
        CHECK_EQ(solve(s), brute(s));
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(string(4000, 'a')), 4000); }), 200);
    return test::finish("2430");
}
