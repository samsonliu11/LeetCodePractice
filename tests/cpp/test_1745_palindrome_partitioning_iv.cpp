#include "test_util.h"

#include "../../C++/1745-palindrome-partitioning-iv.cpp"

static bool brute(const string& s) {
    const auto palindrome = [](const string& t) { return equal(t.begin(), t.end(), t.rbegin()); };
    for (size_t i = 1; i + 1 < s.size(); ++i)
        for (size_t j = i + 1; j < s.size(); ++j)
            if (palindrome(s.substr(0, i)) && palindrome(s.substr(i, j - i)) && palindrome(s.substr(j))) return true;
    return false;
}

int main() {
    const auto solve = [](const string& s) { return Solution().checkPartitioning(s); };
    CHECK_EQ(solve("abcbdd"), true);
    CHECK_EQ(solve("bcbddxy"), false);
    CHECK_EQ(solve("abc"), true);
    for (int round = 0; round < 4000; ++round) {
        const auto s = test::rand_string(test::rand_int(3, 16), round % 2 ? "ab" : "abc");
        CHECK_EQ(solve(s), brute(s));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(string(2000, 'a')), true);
        CHECK_EQ(solve(string(1997, 'a') + "bca"), false);
    }), 50);
    return test::finish("1745");
}
