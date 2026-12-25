#include "test_util.h"

#include "../../C++/1032-stream-of-characters.cpp"

int main() {
    {
        vector<string> words{"cd", "f", "kl"};
        StreamChecker checker(words);
        for (char letter = 'a'; letter <= 'l'; ++letter) {
            CHECK_EQ(checker.query(letter), letter == 'd' || letter == 'f' || letter == 'l');
        }
    }
    for (int round = 0; round < 500; ++round) {
        vector<string> words(test::rand_int(1, 6));
        for (auto& word : words) word = test::rand_string(test::rand_int(1, 6), "abc");
        StreamChecker checker(words);
        string stream;
        for (int step = 0; step < 60; ++step) {
            stream += test::rand_string(1, "abc");
            const bool expected = any_of(words.begin(), words.end(), [&](const string& word) {
                return stream.size() >= word.size() &&
                       stream.compare(stream.size() - word.size(), word.size(), word) == 0;
            });
            CHECK_EQ(checker.query(stream.back()), expected);
        }
    }
    vector<string> words(2000);
    for (auto& word : words) word = test::rand_string(200, "ab");
    CHECK_FAST(test::elapsed_ms([&] {
        StreamChecker checker(words);
        int hits = 0;
        for (int i = 0; i < 40000; ++i) hits += checker.query(i % 2 ? 'a' : 'b');
        CHECK_EQ(hits, 0);
    }), 1000);
    return test::finish("1032");
}
