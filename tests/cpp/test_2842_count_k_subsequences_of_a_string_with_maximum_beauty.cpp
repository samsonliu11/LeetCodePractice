#include "test_util.h"

#include "../../C++/2842-count-k-subsequences-of-a-string-with-maximum-beauty.cpp"

static int solve(string s, int k) {
    return Solution().countKSubsequencesWithMaxBeauty(s, k);
}

int main() {
    CHECK_EQ(solve("bcca", 2), 4);
    CHECK_EQ(solve("abbcd", 4), 2);
    for (int round = 0; round < 600; ++round) {
        const int n = test::rand_int(1, 10), k = test::rand_int(1, n);
        const string s = test::rand_string(n, "abcde");
        map<int, int> byBeauty;
        for (int mask = 1; mask < 1 << n; ++mask) {
            if (__builtin_popcount(static_cast<unsigned>(mask)) != k) continue;
            set<char> letters;
            int beauty = 0;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) letters.insert(s[i]), beauty += static_cast<int>(count(s.begin(), s.end(), s[i]));
            }
            if (static_cast<int>(letters.size()) == k) ++byBeauty[beauty];
        }
        CHECK_EQ(solve(s, k), byBeauty.empty() ? 0 : byBeauty.rbegin()->second);
    }
    CHECK_EQ(solve(string(200000, 'a'), 200000), 0);
    return test::finish("2842");
}
