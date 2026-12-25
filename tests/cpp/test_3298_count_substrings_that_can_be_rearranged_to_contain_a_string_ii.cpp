#include "test_util.h"

#include "../../C++/3298-count-substrings-that-can-be-rearranged-to-contain-a-string-ii.cpp"

static long long solve(string word1, string word2) {
    return Solution().validSubstringCount(word1, word2);
}

int main() {
    CHECK_EQ(solve("bcca", "abc"), 1LL);
    CHECK_EQ(solve("abcabc", "abc"), 10LL);
    CHECK_EQ(solve("abcabc", "aaabc"), 0LL);
    for (int round = 0; round < 3000; ++round) {
        const string a = test::rand_string(test::rand_int(1, 14), "abc"), b = test::rand_string(test::rand_int(1, 5), "abc");
        long long expected = 0;
        for (size_t l = 0; l < a.size(); ++l) {
            map<char, int> count;
            for (size_t r = l; r < a.size(); ++r) {
                ++count[a[r]];
                bool good = true;
                for (char c : b) good = good && count[c] >= std::count(b.begin(), b.end(), c);
                expected += good;
            }
        }
        CHECK_EQ(solve(a, b), expected);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(string(1000000, 'a'), "a"), 500000500000LL); }), 50);
    return test::finish("3298");
}
