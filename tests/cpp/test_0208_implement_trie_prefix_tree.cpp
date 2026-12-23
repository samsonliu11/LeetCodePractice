#include "test_util.h"

#include "../../C++/0208-implement-trie-prefix-tree.cpp"

static string random_word(int longest, char last) {
    string word(test::rand_int(1, longest), 'a');
    for (char& c : word) c = static_cast<char>(test::rand_int('a', last));
    return word;
}

int main() {
    Trie example;
    example.insert("apple");
    CHECK_EQ(example.search("apple"), true);
    CHECK_EQ(example.search("app"), false);
    CHECK_EQ(example.startsWith("app"), true);
    CHECK_EQ(example.startsWith("apples"), false);
    example.insert("app");
    CHECK_EQ(example.search("app"), true);

    for (int round = 0; round < 500; ++round) {
        Trie actual;
        set<string> expected;
        for (int step = 0; step < 60; ++step) {
            const string word = random_word(6, 'b');
            if (test::rand_int(0, 2) == 0) {
                actual.insert(word);
                expected.insert(word);
            }
            const string query = random_word(6, 'b');
            CHECK_EQ(actual.search(query), expected.count(query) > 0);
            const auto it = expected.lower_bound(query);
            CHECK_EQ(actual.startsWith(query), it != expected.end() && it->compare(0, query.size(), query) == 0);
        }
    }

    // Splits one edge at every position, giving the deepest possible tree.
    const string longest(2000, 'z');
    Trie deep;
    for (size_t length = 2000; length > 0; --length) deep.insert(longest.substr(0, length));
    CHECK_EQ(deep.search(longest), true);
    CHECK_EQ(deep.search("z"), true);

    vector<string> words(15000);
    for (string& word : words) {
        word = random_word(1, 'z') + random_word(10, 'z') + longest;
        word.resize(2000);
    }
    const double ms = test::elapsed_ms([&] {
        Trie large;
        for (const string& word : words) large.insert(word);
        for (const string& word : words) CHECK_EQ(large.search(word), true);
    });
    CHECK_FAST(ms, 2000);
    return test::finish("0208");
}
