#include "test_util.h"

#include "../../C++/0030-substring-with-concatenation-of-all-words.cpp"

static vector<int> brute(const string& s, vector<string> words) {
    sort(words.begin(), words.end());
    const size_t width = words[0].size();
    vector<int> starts;
    for (size_t i = 0; i + width * words.size() <= s.size(); ++i) {
        vector<string> parts;
        for (size_t j = 0; j < words.size(); ++j) parts.push_back(s.substr(i + j * width, width));
        sort(parts.begin(), parts.end());
        if (parts == words) starts.push_back(i);
    }
    return starts;
}

int main() {
    const auto solve = [](const string& s, vector<string> words) {
        auto starts = Solution().findSubstring(s, words);
        sort(starts.begin(), starts.end());
        return starts;
    };
    CHECK_EQ(solve("barfoothefoobarman", {"foo", "bar"}), (vector<int>{0, 9}));
    CHECK_EQ(solve("wordgoodgoodgoodbestword", {"word", "good", "best", "word"}), (vector<int>{}));
    CHECK_EQ(solve("barfoofoobarthefoobarman", {"bar", "foo", "the"}), (vector<int>{6, 9, 12}));
    CHECK_EQ(solve("a", {"aa"}), (vector<int>{}));
    for (int round = 0; round < 3000; ++round) {
        const int width = test::rand_int(1, 3);
        vector<string> words(test::rand_int(1, 4));
        for (auto& word : words) word = test::rand_string(width, "ab");
        const auto s = test::rand_string(test::rand_int(1, 40), "ab");
        CHECK_EQ(solve(s, words), brute(s, words));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(string(10000, 'a'), vector<string>(5000, "a")).size(), size_t{5001});
        CHECK_EQ(solve(string(10000, 'a'), vector<string>(300, string(30, 'a'))).size(), size_t{1001});
    }), 100);
    return test::finish("0030");
}
