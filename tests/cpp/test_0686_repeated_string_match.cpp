#include "test_util.h"
#include "../../C++/0686-repeated-string-match.cpp"

static int brute(const string& a, const string& b) {
    string t;
    for (int count = 1; count <= static_cast<int>(b.size() / a.size()) + 2; ++count) {
        t += a;
        if (t.find(b) != string::npos) return count;
    }
    return -1;
}

static string random_string(int len, int alpha) {
    string s(len, 'a');
    for (char& c : s) c = 'a' + test::rand_int(0, alpha - 1);
    return s;
}

int main() {
    CHECK_EQ(Solution().repeatedStringMatch("abcd", "cdabcdab"), 3);
    CHECK_EQ(Solution().repeatedStringMatch("a", "aa"), 2);

    CHECK_EQ(Solution().repeatedStringMatch("a", "a"), 1);
    CHECK_EQ(Solution().repeatedStringMatch("abc", "b"), 1);
    CHECK_EQ(Solution().repeatedStringMatch("abc", "cab"), 2);
    CHECK_EQ(Solution().repeatedStringMatch("abc", "acb"), -1);
    CHECK_EQ(Solution().repeatedStringMatch("aaaaaaaaab", "ba"), 2);

    for (int iter = 0; iter < 20000; ++iter) {
        const int alpha = test::rand_int(1, 3);
        const string a = random_string(test::rand_int(1, 6), alpha);
        string b;
        if (test::rand_int(0, 1)) {
            string big;
            for (int i = 0; i < 5; ++i) big += a;
            const int start = test::rand_int(0, big.size() - 1);
            b = big.substr(start, test::rand_int(1, big.size() - start));
        } else {
            b = random_string(test::rand_int(1, 12), alpha);
        }
        CHECK_EQ(Solution().repeatedStringMatch(a, b), brute(a, b));
    }

    const string a = string(9999, 'a') + "b";
    const string b = string(9999, 'a') + "c";
    string yes;
    for (int i = 0; i < 10000; ++i) yes += "ab"[i % 2];
    int miss = 0, hit = 0;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 20; ++rep) {
            miss = Solution().repeatedStringMatch(a, b);
            hit = Solution().repeatedStringMatch("ba", yes);
        }
    });
    CHECK_EQ(miss, -1);
    CHECK_EQ(hit, 5001);
    CHECK_FAST(ms, 2000);

    return test::finish("0686");
}
