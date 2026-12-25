#include "test_util.h"

#include "../../C++/2272-substring-with-largest-variance.cpp"

static int solve(string s) {
    return Solution().largestVariance(s);
}

int main() {
    CHECK_EQ(solve("aababbb"), 3);
    CHECK_EQ(solve("abcde"), 0);
    for (int round = 0; round < 2000; ++round) {
        const string s = test::rand_string(test::rand_int(1, 14), "abc");
        int best = 0;
        for (size_t l = 0; l < s.size(); ++l) {
            map<char, int> count;
            for (size_t r = l; r < s.size(); ++r) {
                ++count[s[r]];
                for (const auto& a : count) {
                    for (const auto& b : count) best = max(best, a.second - b.second);
                }
            }
        }
        CHECK_EQ(solve(s), best);
    }
    CHECK_EQ(solve(string(9999, 'a') + "b"), 9998);
    return test::finish("2272");
}
