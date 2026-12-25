#include "test_util.h"

#include "../../C++/3441-minimum-cost-good-caption.cpp"

static string solve(string caption) {
    return Solution().minCostGoodCaption(caption);
}

int main() {
    CHECK_EQ(solve("cdcd"), "cccc");
    CHECK_EQ(solve("aca"), "aaa");
    CHECK_EQ(solve("bc"), "");
    for (int round = 0; round < 500; ++round) {
        const int n = test::rand_int(1, 7);
        const string s = test::rand_string(n, "abcd");
        string best;
        int least = INT_MAX, limit = 1;
        for (int i = 0; i < n; ++i) limit *= 4;
        // Letters beyond the used range never help.
        for (int code = 0; code < limit; ++code) {
            string t;
            int cost = 0;
            for (int i = 0, rest = code; i < n; ++i, rest /= 4) t += static_cast<char>('a' + rest % 4), cost += abs(t[i] - s[i]);
            bool good = true;
            for (int i = 0, j; i < n; i = j) {
                for (j = i; j < n && t[j] == t[i];) ++j;
                good = good && j - i >= 3;
            }
            if (good && (cost < least || (cost == least && t < best))) least = cost, best = t;
        }
        CHECK_EQ(solve(s), best);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_string(50000, "abcxyz")).size() == 50000); }), 200);
    return test::finish("3441");
}
