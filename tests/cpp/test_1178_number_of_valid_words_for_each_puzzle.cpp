#include "test_util.h"

#include "../../C++/1178-number-of-valid-words-for-each-puzzle.cpp"

static vector<int> solve(vector<string> words, vector<string> puzzles) {
    return Solution().findNumOfValidWords(words, puzzles);
}

int main() {
    CHECK_EQ(solve({"aaaa", "asas", "able", "ability", "actt", "actor", "access"}, {"aboveyz", "abrodyz", "abslute", "absoryz", "actresz", "gaswxyz"}), (vector<int>{1, 1, 3, 2, 4, 0}));
    CHECK_EQ(solve({"apple", "pleas", "please"}, {"aelwxyz", "aelpxyz", "aelpsxy", "saelpxy", "xaelpsy"}), (vector<int>{0, 1, 3, 2, 0}));
    const auto puzzle = [](string letters) {
        shuffle(letters.begin(), letters.end(), test::rng());
        return letters.substr(0, 7);
    };
    for (int round = 0; round < 500; ++round) {
        vector<string> words(20), puzzles(5);
        for (auto& w : words) w = test::rand_string(test::rand_int(4, 7), "abcdefghi");
        for (auto& p : puzzles) p = puzzle("abcdefghi");
        vector<int> expected;
        for (const auto& p : puzzles) {
            expected.push_back(static_cast<int>(count_if(words.begin(), words.end(), [&](const string& w) {
                return w.find(p[0]) != string::npos && w.find_first_not_of(p) == string::npos;
            })));
        }
        CHECK_EQ(solve(words, puzzles), expected);
    }
    vector<string> words(100000), puzzles(10000);
    for (auto& w : words) w = test::rand_string(50, puzzle("abcdefghijklmnopqrstuvwxyz"));
    for (auto& p : puzzles) p = puzzle("abcdefghijklmnopqrstuvwxyz");
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(words, puzzles).size() == 10000); }), 500);
    return test::finish("1178");
}
