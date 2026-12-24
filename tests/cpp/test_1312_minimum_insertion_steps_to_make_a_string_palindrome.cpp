#include "test_util.h"

#include "../../C++/1312-minimum-insertion-steps-to-make-a-string-palindrome.cpp"

// Every character outside a longest palindromic subsequence needs exactly one insertion.
static int brute(const string& s) {
    int longest = 0;
    for (int mask = 1; mask < 1 << s.size(); ++mask) {
        string kept;
        for (size_t i = 0; i < s.size(); ++i)
            if (mask >> i & 1) kept += s[i];
        if (equal(kept.begin(), kept.end(), kept.rbegin())) longest = max(longest, static_cast<int>(kept.size()));
    }
    return static_cast<int>(s.size()) - longest;
}

int main() {
    const auto solve = [](const string& s) { return Solution().minInsertions(s); };
    CHECK_EQ(solve("zzazz"), 0);
    CHECK_EQ(solve("mbadm"), 2);
    CHECK_EQ(solve("leetcode"), 5);
    CHECK_EQ(solve("g"), 0);
    for (int round = 0; round < 1000; ++round) {
        const auto s = test::rand_string(test::rand_int(1, 10), round % 2 ? "ab" : "abcd");
        CHECK_EQ(solve(s), brute(s));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(string(500, 'a')), 0);
        CHECK_EQ(solve(string(250, 'a') + string(250, 'b')), 250);
    }), 20);
    return test::finish("1312");
}
