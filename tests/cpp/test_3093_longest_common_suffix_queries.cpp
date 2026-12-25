#include "test_util.h"

#include "../../C++/3093-longest-common-suffix-queries.cpp"

static vector<int> solve(vector<string> wordsContainer, vector<string> wordsQuery) {
    return Solution().stringIndices(wordsContainer, wordsQuery);
}

int main() {
    CHECK_EQ(solve({"abcd", "bcd", "xbcd"}, {"cd", "bcd", "xyz"}), (vector<int>{1, 1, 1}));
    CHECK_EQ(solve({"abcdefgh", "poiuygh", "ghghgh"}, {"gh", "acbfgh", "acbfegh"}), (vector<int>{2, 0, 2}));
    for (int round = 0; round < 1500; ++round) {
        vector<string> words(test::rand_int(1, 7)), queries(4);
        for (auto& w : words) w = test::rand_string(test::rand_int(1, 6), "ab");
        for (auto& w : queries) w = test::rand_string(test::rand_int(1, 6), "ab");
        vector<int> expected;
        for (const auto& q : queries) {
            tuple<int, int, int> best{1, 0, 0};
            for (size_t i = 0; i < words.size(); ++i) {
                const string& w = words[i];
                int common = 0;
                while (common < static_cast<int>(min(q.size(), w.size())) && q[q.size() - 1 - common] == w[w.size() - 1 - common]) ++common;
                best = min(best, {-common, static_cast<int>(w.size()), static_cast<int>(i)});
            }
            expected.push_back(get<2>(best));
        }
        CHECK_EQ(solve(words, queries), expected);
    }
    vector<string> words(100);
    for (auto& w : words) w = test::rand_string(5000, "abcdefghij");
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(words, words)[99] == 99); }), 700);
    return test::finish("3093");
}
