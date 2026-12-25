#include "test_util.h"

#include "../../C++/1397-find-all-good-strings.cpp"

static int brute(string s, const string& last, const string& evil) {
    int good = 0;
    while (true) {
        good += s.find(evil) == string::npos;
        if (s == last) return good;
        size_t i = s.size() - 1;
        for (; s[i] == 'z'; --i) s[i] = 'a';
        ++s[i];
    }
}

int main() {
    const auto solve = [](int n, string s1, string s2, string evil) {
        return Solution().findGoodStrings(n, s1, s2, evil);
    };
    CHECK_EQ(solve(2, "aa", "da", "b"), 51);
    CHECK_EQ(solve(8, "leetcode", "leetgoes", "leet"), 0);
    CHECK_EQ(solve(2, "gx", "gz", "x"), 2);
    for (int round = 0; round < 400; ++round) {
        const int n = test::rand_int(1, 3);
        const string letters = round % 2 ? "abc" : "abmyz";
        auto a = test::rand_string(n, letters), b = test::rand_string(n, letters);
        if (a > b) swap(a, b);
        const auto evil = test::rand_string(test::rand_int(1, 3), "ab");
        CHECK_EQ(solve(n, a, b, evil), brute(a, b, evil));
    }
    // Longer strings within a narrow range keep the enumeration small.
    for (int round = 0; round < 300; ++round) {
        const auto head = test::rand_string(6, "ab");
        auto a = test::rand_string(2, "abc"), b = test::rand_string(2, "abcz");
        if (a > b) swap(a, b);
        const auto evil = test::rand_string(test::rand_int(1, 5), "ab");
        CHECK_EQ(solve(8, head + a, head + b, evil), brute(head + a, head + b, evil));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(500, string(500, 'a'), string(500, 'z'), string(50, 'a')) > 0);
        CHECK_EQ(solve(500, string(500, 'a'), string(500, 'z'), "a") >= 0, true);
    }), 300);
    return test::finish("1397");
}
