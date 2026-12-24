#include "test_util.h"

#include "../../C++/2223-sum-of-scores-of-built-strings.cpp"

static long long brute(const string& s) {
    long long total = 0;
    for (size_t i = 0; i < s.size(); ++i)
        for (size_t j = i; j < s.size() && s[j] == s[j - i]; ++j) ++total;
    return total;
}

int main() {
    const auto solve = [](const string& s) { return Solution().sumScores(s); };
    CHECK_EQ(solve("babab"), 9LL);
    CHECK_EQ(solve("azbazbzaz"), 14LL);
    CHECK_EQ(solve("z"), 1LL);
    for (int round = 0; round < 3000; ++round) {
        const auto s = test::rand_string(test::rand_int(1, 30), round % 2 ? "ab" : "abc");
        CHECK_EQ(solve(s), brute(s));
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(string(100000, 'a')), 5000050000LL); }), 50);
    return test::finish("2223");
}
