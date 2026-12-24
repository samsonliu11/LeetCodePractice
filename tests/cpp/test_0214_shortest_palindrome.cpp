#include "test_util.h"

#include "../../C++/0214-shortest-palindrome.cpp"

static string brute(const string& s) {
    for (size_t added = 0;; ++added) {
        const string candidate = string(s.rbegin(), s.rbegin() + added) + s;
        if (equal(candidate.begin(), candidate.end(), candidate.rbegin())) return candidate;
    }
}

int main() {
    const auto solve = [](const string& s) { return Solution().shortestPalindrome(s); };
    CHECK_EQ(solve("aacecaaa"), string("aaacecaaa"));
    CHECK_EQ(solve("abcd"), string("dcbabcd"));
    CHECK_EQ(solve(""), string());
    CHECK_EQ(solve("a"), string("a"));
    for (int round = 0; round < 3000; ++round) {
        const auto s = test::rand_string(test::rand_int(0, 14), round % 2 ? "ab" : "abc");
        CHECK_EQ(solve(s), brute(s));
    }
    const string repeated(50000, 'a');
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(repeated) == repeated);
        CHECK(solve(repeated.substr(1) + "b") == "b" + repeated.substr(1) + "b");
    }), 50);
    return test::finish("0214");
}
