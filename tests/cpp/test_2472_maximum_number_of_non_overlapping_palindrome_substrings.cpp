#include "test_util.h"

#include "../../C++/2472-maximum-number-of-non-overlapping-palindrome-substrings.cpp"

static int solve(string s, int k) {
    return Solution().maxPalindromes(s, k);
}

int main() {
    CHECK_EQ(solve("abaccdbbd", 3), 2);
    CHECK_EQ(solve("adbcda", 2), 0);
    for (int round = 0; round < 3000; ++round) {
        const int n = test::rand_int(1, 14), k = test::rand_int(1, min(n, 5));
        const string s = test::rand_string(n, round % 2 ? "ab" : "abc");
        vector<int> best(n + 1);
        for (int end = 1; end <= n; ++end) {
            best[end] = best[end - 1];
            for (int start = 0; start + k <= end; ++start) {
                const string part = s.substr(start, end - start);
                if (equal(part.begin(), part.end(), part.rbegin())) best[end] = max(best[end], best[start] + 1);
            }
        }
        CHECK_EQ(solve(s, k), best[n]);
    }
    CHECK_EQ(solve(string(2000, 'a'), 999), 2);
    return test::finish("2472");
}
