#include "test_util.h"
#include "../../C++/0005-longest-palindromic-substring.cpp"

static bool is_palindrome(const string& s) {
    return equal(s.begin(), s.begin() + s.size() / 2, s.rbegin());
}

static size_t brute_longest(const string& s) {
    size_t best = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        for (size_t j = i; j < s.size(); ++j) {
            if (j - i + 1 > best && is_palindrome(s.substr(i, j - i + 1))) best = j - i + 1;
        }
    }
    return best;
}

static void check_answer(const string& s) {
    const string got = Solution().longestPalindrome(s);
    CHECK(is_palindrome(got));
    CHECK(s.find(got) != string::npos);
    CHECK_EQ(static_cast<int>(got.size()), static_cast<int>(brute_longest(s)));
}

int main() {
    {
        const string got = Solution().longestPalindrome("babad");
        CHECK(got == "bab" || got == "aba");
    }
    CHECK_EQ(Solution().longestPalindrome("cbbd"), string("bb"));

    for (const string s : {"a", "ab", "aa", "abba", "abcba", "racecar", "forgeeksskeegfor", "0110", "aAa", "Aa"}) {
        check_answer(s);
    }

    const string alphabets[] = {"ab", "abc", "a0Z"};
    for (int iter = 0; iter < 3000; ++iter) {
        const string& alphabet = alphabets[iter % 3];
        string s(test::rand_int(1, 40), ' ');
        for (char& c : s) c = alphabet[test::rand_int(0, alphabet.size() - 1)];
        check_answer(s);
    }

    string same(1000, 'z');
    CHECK_EQ(Solution().longestPalindrome(same), same);
    string mixed(1000, ' ');
    for (char& c : mixed) c = "ab"[test::rand_int(0, 1)];
    check_answer(mixed);

    return test::finish("0005");
}
