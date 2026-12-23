#include "test_util.h"

#include "../../C++/0211-design-add-and-search-words-data-structure.cpp"

static bool matches(const string& word, const string& pattern) {
    if (word.size() != pattern.size()) return false;
    for (size_t i = 0; i < word.size(); ++i) {
        if (pattern[i] != '.' && pattern[i] != word[i]) return false;
    }
    return true;
}

static string random_word(int length, int letters) {
    string word(length, 'a');
    for (char& c : word) c = static_cast<char>('a' + test::rand_int(0, letters - 1));
    return word;
}

int main() {
    WordDictionary example;
    CHECK_EQ(example.search("a"), false);
    for (const char* word : {"bad", "dad", "mad"}) example.addWord(word);
    CHECK_EQ(example.search("pad"), false);
    CHECK_EQ(example.search("bad"), true);
    CHECK_EQ(example.search(".ad"), true);
    CHECK_EQ(example.search("b.."), true);
    CHECK_EQ(example.search(".."), false);

    for (int round = 0; round < 300; ++round) {
        WordDictionary actual;
        vector<string> words;
        for (int step = 0; step < 50; ++step) {
            words.push_back(random_word(test::rand_int(1, 5), 3));
            actual.addWord(words.back());
            string pattern = random_word(test::rand_int(1, 5), 3);
            for (int dots = test::rand_int(0, 2); dots > 0; --dots) {
                pattern[test::rand_int(0, static_cast<int>(pattern.size()) - 1)] = '.';
            }
            CHECK_EQ(actual.search(pattern),
                     any_of(words.begin(), words.end(), [&](const string& w) { return matches(w, pattern); }));
        }
    }

    const double ms = test::elapsed_ms([] {
        WordDictionary large;
        for (int i = 0; i < 5000; ++i) large.addWord(random_word(25, 26));
        for (int i = 0; i < 5000; ++i) large.search(".." + random_word(23, 26));
    });
    CHECK_FAST(ms, 1000);
    return test::finish("0211");
}
