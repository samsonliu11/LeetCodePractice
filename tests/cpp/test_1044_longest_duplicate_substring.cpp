#include "test_util.h"

#include "../../C++/1044-longest-duplicate-substring.cpp"

static size_t brute(const string& s) {
    for (size_t length = s.size() - 1; length > 0; --length) {
        set<string> seen;
        for (size_t i = 0; i + length <= s.size(); ++i)
            if (!seen.insert(s.substr(i, length)).second) return length;
    }
    return 0;
}

static bool repeats(const string& s, const string& part) {
    if (part.empty()) return true;
    const size_t first = s.find(part);
    return first != string::npos && s.find(part, first + 1) != string::npos;
}

int main() {
    const auto solve = [](const string& s) { return Solution().longestDupSubstring(s); };
    CHECK_EQ(solve("banana"), string("ana"));
    CHECK_EQ(solve("abcd"), string());
    CHECK_EQ(solve("aa"), string("a"));
    for (int round = 0; round < 3000; ++round) {
        const auto s = test::rand_string(test::rand_int(2, 30), string("abcdefgh").substr(0, test::rand_int(1, 8)));
        const auto answer = solve(s);
        CHECK_EQ(answer.size(), brute(s));
        CHECK(repeats(s, answer));
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(string(30000, 'a')), string(29999, 'a')); }), 100);
    const auto half = test::rand_string(15000, "abcdefghijklmnopqrstuvwxyz");
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(half + half), half); }), 100);
    string fibonacci = "a", previous = "b";
    while (fibonacci.size() < 30000) previous = exchange(fibonacci, fibonacci + previous);
    fibonacci.resize(30000);
    CHECK_FAST(test::elapsed_ms([&] { CHECK(repeats(fibonacci, solve(fibonacci))); }), 100);
    return test::finish("1044");
}
