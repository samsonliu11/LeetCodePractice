#include "test_util.h"

#include "../../C++/2030-smallest-k-length-subsequence-with-occurrences-of-a-letter.cpp"

static string solve(string s, int k, char letter, int repetition) {
    return Solution().smallestSubsequence(s, k, letter, repetition);
}

int main() {
    CHECK_EQ(solve("leet", 3, 'e', 1), "eet");
    CHECK_EQ(solve("leetcode", 4, 'e', 2), "ecde");
    CHECK_EQ(solve("bb", 2, 'b', 2), "bb");
    for (int round = 0; round < 3000; ++round) {
        const int n = test::rand_int(1, 10);
        const string s = test::rand_string(n, "abc");
        const char letter = s[test::rand_int(0, n - 1)];
        const int repetition = test::rand_int(1, static_cast<int>(count(s.begin(), s.end(), letter)));
        const int k = test::rand_int(repetition, n);
        string best = "~";
        for (int mask = 0; mask < 1 << n; ++mask) {
            string t;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) t += s[i];
            }
            if (static_cast<int>(t.size()) == k && count(t.begin(), t.end(), letter) >= repetition) best = min(best, t);
        }
        CHECK_EQ(solve(s, k, letter, repetition), best);
    }
    CHECK_EQ(solve(string(25000, 'b') + string(25000, 'a'), 25001, 'b', 1), "b" + string(25000, 'a'));
    return test::finish("2030");
}
