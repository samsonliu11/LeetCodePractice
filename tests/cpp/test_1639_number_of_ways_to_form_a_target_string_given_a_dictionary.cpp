#include "test_util.h"

#include "../../C++/1639-number-of-ways-to-form-a-target-string-given-a-dictionary.cpp"

static int brute(const vector<string>& words, const string& target, size_t column, size_t j) {
    if (j == target.size()) return 1;
    int ways = 0;
    for (size_t k = column; k < words[0].size(); ++k) {
        for (const string& word : words) {
            if (word[k] == target[j]) ways += brute(words, target, k + 1, j + 1);
        }
    }
    return ways;
}

int main() {
    const auto solve = [](vector<string> words, string target) {
        return Solution().numWays(words, target);
    };
    CHECK_EQ(solve({"acca", "bbbb", "caca"}, "aba"), 6);
    CHECK_EQ(solve({"abba", "baab"}, "bab"), 4);
    for (int round = 0; round < 1500; ++round) {
        vector<string> words(test::rand_int(1, 4));
        const int columns = test::rand_int(1, 6);
        for (auto& word : words) word = test::rand_string(columns, "ab");
        const auto target = test::rand_string(test::rand_int(1, 5), "ab");
        CHECK_EQ(solve(words, target), brute(words, target, 0, 0));
    }
    const vector<string> large(1000, string(1000, 'a'));
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(large, string(500, 'a')) >= 0);
        CHECK_EQ(solve({string(1000, 'a')}, string(1000, 'a')), 1);
    }), 200);
    return test::finish("1639");
}
