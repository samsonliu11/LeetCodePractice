#include "test_util.h"

#include "../../C++/3333-find-the-original-typed-string-ii.cpp"

static int solve(string word, int k) {
    return Solution().possibleStringCount(word, k);
}

int main() {
    CHECK_EQ(solve("aabbccdd", 7), 5);
    CHECK_EQ(solve("aabbccdd", 8), 1);
    CHECK_EQ(solve("aaabbb", 3), 8);
    for (int round = 0; round < 2000; ++round) {
        const string word = test::rand_string(test::rand_int(1, 14), "ab");
        const int k = test::rand_int(1, 16);
        map<int, long long> lengths{{0, 1}};
        for (size_t i = 0, j; i < word.size(); i = j) {
            for (j = i; j < word.size() && word[j] == word[i];) ++j;
            map<int, long long> next;
            for (const auto& [length, count] : lengths) {
                for (size_t kept = 1; kept <= j - i; ++kept) next[length + static_cast<int>(kept)] += count;
            }
            lengths.swap(next);
        }
        long long expected = 0;
        for (const auto& [length, count] : lengths) expected += length >= k ? count : 0;
        CHECK_EQ(solve(word, k), static_cast<int>(expected));
    }
    string pairs;
    for (int i = 0; i < 250000; ++i) pairs += i % 2 ? "aa" : "bb";
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(pairs, 2000) > 0); CHECK(solve(pairs.substr(0, 3998), 2000) > 0); }), 200);
    return test::finish("3333");
}
