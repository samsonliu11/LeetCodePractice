#include "test_util.h"
#include "../../C++/1044-longest-duplicate-substring.cpp"

static int occurrences(const string& s, const string& t) {
    int count = 0;
    for (size_t i = 0; i + t.size() <= s.size(); ++i) count += s.compare(i, t.size(), t) == 0;
    return count;
}

static size_t brute(const string& s) {
    size_t best = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        for (size_t j = i + 1; j < s.size(); ++j) {
            size_t h = 0;
            while (j + h < s.size() && s[i + h] == s[j + h]) ++h;
            best = max(best, h);
        }
    }
    return best;
}

static void check_case(const string& s) {
    const string got = Solution().longestDupSubstring(s);
    CHECK_EQ(static_cast<int>(got.size()), static_cast<int>(brute(s)));
    if (!got.empty()) CHECK(occurrences(s, got) >= 2);
}

int main() {
    CHECK_EQ(Solution().longestDupSubstring("banana"), string("ana"));
    CHECK_EQ(Solution().longestDupSubstring("abcd"), string(""));

    CHECK_EQ(Solution().longestDupSubstring("aa"), string("a"));
    CHECK_EQ(Solution().longestDupSubstring("ab"), string(""));
    CHECK_EQ(Solution().longestDupSubstring("aaaaa"), string("aaaa"));
    CHECK_EQ(Solution().longestDupSubstring("abcabcabc"), string("abcabc"));
    check_case("mississippi");

    for (int iter = 0; iter < 3000; ++iter) {
        string s(test::rand_int(2, 40), ' ');
        const int sigma = 1 + iter % 4;
        for (char& c : s) c = static_cast<char>('a' + test::rand_int(0, sigma - 1));
        check_case(s);
    }

    string same(30000, 'z'), rnd(30000, ' '), periodic(30000, ' ');
    for (char& c : rnd) c = static_cast<char>('a' + test::rand_int(0, 25));
    for (int i = 0; i < 30000; ++i) periodic[i] = static_cast<char>('a' + (i * 7 % 13) % 26);
    string a, b, c;
    const double ms = test::elapsed_ms([&] {
        a = Solution().longestDupSubstring(same);
        b = Solution().longestDupSubstring(rnd);
        c = Solution().longestDupSubstring(periodic);
    });
    CHECK_EQ(static_cast<int>(a.size()), 29999);
    CHECK(occurrences(rnd, b) >= 2);
    CHECK_EQ(static_cast<int>(c.size()), 29987);
    CHECK_FAST(ms, 2000.0);

    return test::finish("1044");
}
