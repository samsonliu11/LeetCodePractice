#include "test_util.h"

#include "../../C++/2227-encrypt-and-decrypt-strings.cpp"

int main() {
    {
        auto init0 = vector<char>({'a', 'b', 'c', 'd'});
        auto init1 = vector<string>({"ei", "zf", "ei", "am"});
        auto init2 = vector<string>({"abcd", "acbd", "adbc", "badc", "dacb", "cadb", "cbda", "abad"});
        Encrypter object(init0, init1, init2);
        CHECK_EQ(object.encrypt(string("abcd")), (string("eizfeiam")));
        CHECK_EQ(object.decrypt(string("eizfeiam")), (int(2)));
    }
    for (int round = 0; round < 300; ++round) {
        vector<char> keys{'a', 'b', 'c', 'd'};
        shuffle(keys.begin(), keys.end(), test::rng());
        keys.resize(test::rand_int(2, 4));
        vector<string> values(keys.size());
        for (auto& value : values) value = test::rand_string(2, "xy");
        set<string> words;
        for (int i = 0; i < 25; ++i) words.insert(test::rand_string(test::rand_int(1, 4), "abcd"));
        vector<string> dictionary(words.begin(), words.end());
        Encrypter object(keys, values, dictionary);
        for (int i = 0; i < 10; ++i) {
            const string text = test::rand_string(2 * test::rand_int(1, 4), "xy");
            int expected = 0;
            for (const auto& word : dictionary) {
                bool fits = 2 * word.size() == text.size();
                for (size_t j = 0; fits && j < word.size(); ++j) {
                    const auto at = find(keys.begin(), keys.end(), word[j]);
                    fits = at != keys.end() && values[at - keys.begin()] == text.substr(2 * j, 2);
                }
                expected += fits;
            }
            CHECK_EQ(object.decrypt(text), expected);
        }
        CHECK_EQ(object.encrypt("e"), string());
    }
    return test::finish("2227");
}
