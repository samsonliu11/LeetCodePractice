#include "test_util.h"

#include "../../C++/1255-maximum-score-words-formed-by-letters.cpp"

static int brute(const vector<string>& words, const vector<char>& letters, const vector<int>& score) {
    int best = 0;
    for (int mask = 0; mask < 1 << words.size(); ++mask) {
        multiset<char> left(letters.begin(), letters.end());
        int total = 0;
        bool possible = true;
        for (size_t i = 0; i < words.size(); ++i) {
            if (!(mask >> i & 1)) continue;
            for (char letter : words[i]) {
                const auto found = left.find(letter);
                possible = possible && found != left.end();
                if (!possible) break;
                left.erase(found);
                total += score[letter - 'a'];
            }
        }
        if (possible) best = max(best, total);
    }
    return best;
}

int main() {
    const auto solve = [](vector<string> words, vector<char> letters, vector<int> score) {
        return Solution().maxScoreWords(words, letters, score);
    };
    CHECK_EQ(solve({"dog", "cat", "dad", "good"}, {'a', 'a', 'c', 'd', 'd', 'd', 'g', 'o', 'o'}, {1, 0, 9, 5, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}),
             23);
    CHECK_EQ(solve({"xxxz", "ax", "bx", "cx"}, {'z', 'a', 'b', 'c', 'x', 'x', 'x'}, {4, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0, 10}),
             27);
    CHECK_EQ(solve({"leetcode"}, {'l', 'e', 't', 'c', 'o', 'd'}, {0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0}),
             0);
    for (int round = 0; round < 500; ++round) {
        vector<string> words(test::rand_int(1, 6));
        for (auto& word : words) word = test::rand_string(test::rand_int(1, 4), "abcz");
        const auto pile = test::rand_string(test::rand_int(1, 12), "abcz");
        const vector<char> letters(pile.begin(), pile.end());
        const auto score = test::rand_ints(26, 0, 10);
        CHECK_EQ(solve(words, letters, score), brute(words, letters, score));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<string>(14, "ab"), vector<char>(100, 'a'), vector<int>(26, 10)), 0);
        vector<char> plenty(14, 'a');
        CHECK_EQ(solve(vector<string>(14, "a"), plenty, vector<int>(26, 10)), 140);
    }), 100);
    return test::finish("1255");
}
