#include "test_util.h"

#include "../../C++/2014-longest-subsequence-repeated-k-times.cpp"

static string solve(string s, int k) {
    return Solution().longestSubsequenceRepeatedK(s, k);
}

int main() {
    CHECK_EQ(solve("letsleetcode", 2), "let");
    CHECK_EQ(solve("bb", 2), "b");
    CHECK_EQ(solve("ab", 2), "");
    for (int round = 0; round < 400; ++round) {
        const int k = test::rand_int(2, 4), n = test::rand_int(2, min(14, 8 * k - 1));
        const string s = test::rand_string(n, "abc");
        string best;
        for (int mask = 1; mask < 1 << n; ++mask) {
            string part;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) part += s[i];
            }
            if (static_cast<int>(part.size()) * k > n) continue;
            size_t at = 0;
            string all;
            for (int i = 0; i < k; ++i) all += part;
            for (char c : s) at += at < all.size() && all[at] == c;
            if (at == all.size() && make_pair(part.size(), part) > make_pair(best.size(), best)) best = part;
        }
        CHECK_EQ(solve(s, k), best);
    }
    string s;
    for (int i = 0; i < 285; ++i) s += i % 2 ? "abcdefg" : "gfedcba";
    CHECK_FAST(test::elapsed_ms([&] { CHECK(!solve(s, 285).empty()); }), 400);
    return test::finish("2014");
}
