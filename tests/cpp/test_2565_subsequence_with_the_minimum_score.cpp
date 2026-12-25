#include "test_util.h"

#include "../../C++/2565-subsequence-with-the-minimum-score.cpp"

static int solve(string s, string t) {
    return Solution().minimumScore(s, t);
}

int main() {
    CHECK_EQ(solve("abacaba", "bzaa"), 1);
    CHECK_EQ(solve("cde", "xyz"), 3);
    for (int round = 0; round < 4000; ++round) {
        const string s = test::rand_string(test::rand_int(1, 9), "abc"), t = test::rand_string(test::rand_int(1, 7), "abc");
        const int m = static_cast<int>(t.size());
        int best = m;
        for (int l = 0; l <= m; ++l) {
            for (int r = l; r <= m; ++r) {
                const string kept = t.substr(0, l) + t.substr(r);
                size_t at = 0;
                for (char c : s) at += at < kept.size() && kept[at] == c;
                if (at == kept.size()) best = min(best, r - l);
            }
        }
        CHECK_EQ(solve(s, t), best);
    }
    CHECK_EQ(solve(string(100000, 'a'), string(100000, 'a')), 0);
    return test::finish("2565");
}
