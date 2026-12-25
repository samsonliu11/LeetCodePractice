#include "test_util.h"

#include "../../C++/2781-length-of-the-longest-valid-substring.cpp"

static int brute(const string& word, const vector<string>& forbidden) {
    int longest = 0;
    for (size_t i = 0; i < word.size(); ++i) {
        for (size_t size = 1; i + size <= word.size(); ++size) {
            const string part = word.substr(i, size);
            if (none_of(forbidden.begin(), forbidden.end(),
                        [&](const string& bad) { return part.find(bad) != string::npos; })) {
                longest = max(longest, static_cast<int>(size));
            }
        }
    }
    return longest;
}

int main() {
    const auto solve = [](string word, vector<string> forbidden) {
        return Solution().longestValidSubstring(word, forbidden);
    };
    CHECK_EQ(solve("cbaaaabc", {"aaa", "cb"}), 4);
    CHECK_EQ(solve("leetcode", {"de", "le", "e"}), 4);
    for (int round = 0; round < 1500; ++round) {
        const auto word = test::rand_string(test::rand_int(1, 16), "abc");
        vector<string> forbidden(test::rand_int(1, 5));
        for (auto& bad : forbidden) bad = test::rand_string(test::rand_int(1, 5), "abc");
        CHECK_EQ(solve(word, forbidden), brute(word, forbidden));
    }
    vector<string> many(100000);
    for (auto& bad : many) bad = test::rand_string(10, "abcdefgh");
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(string(100000, 'z'), many), 100000);
        CHECK_EQ(solve(string(100000, 'a'), {"aaaaaaaaaa"}), 9);
    }), 1000);
    return test::finish("2781");
}
