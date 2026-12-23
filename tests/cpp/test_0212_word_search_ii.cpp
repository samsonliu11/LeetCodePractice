#include "test_util.h"

#include "../../C++/0212-word-search-ii.cpp"

using Board = vector<vector<char>>;

static bool trace(Board& board, const string& word, size_t i, int r, int c) {
    if (i == word.size()) return true;
    if (r < 0 || c < 0 || r >= static_cast<int>(board.size()) || c >= static_cast<int>(board[0].size())) return false;
    if (board[r][c] != word[i]) return false;
    board[r][c] = '*';
    const bool found = trace(board, word, i + 1, r + 1, c) || trace(board, word, i + 1, r - 1, c) ||
                       trace(board, word, i + 1, r, c + 1) || trace(board, word, i + 1, r, c - 1);
    board[r][c] = word[i];
    return found;
}

static vector<string> brute(Board board, const vector<string>& words) {
    vector<string> found;
    for (const string& word : words) {
        bool present = false;
        for (int r = 0; r < static_cast<int>(board.size()); ++r)
            for (int c = 0; c < static_cast<int>(board[0].size()); ++c) present = present || trace(board, word, 0, r, c);
        if (present) found.push_back(word);
    }
    sort(found.begin(), found.end());
    return found;
}

static vector<string> solve(Board board, vector<string> words) {
    const Board original = board;
    vector<string> found = Solution().findWords(board, words);
    CHECK(board == original);
    sort(found.begin(), found.end());
    return found;
}

static string random_word(int longest, int letters) {
    string word(test::rand_int(1, longest), 'a');
    for (char& c : word) c = static_cast<char>('a' + test::rand_int(0, letters - 1));
    return word;
}

int main() {
    CHECK_EQ(solve({{'o', 'a', 'a', 'n'}, {'e', 't', 'a', 'e'}, {'i', 'h', 'k', 'r'}, {'i', 'f', 'l', 'v'}},
                   {"oath", "pea", "eat", "rain"}),
             (vector<string>{"eat", "oath"}));
    CHECK_EQ(solve({{'a', 'b'}, {'c', 'd'}}, {"abcb"}), vector<string>{});
    CHECK_EQ(solve({{'a'}}, {"a"}), vector<string>{"a"});
    for (int round = 0; round < 1000; ++round) {
        Board board(test::rand_int(1, 4), vector<char>(test::rand_int(1, 4)));
        for (auto& row : board)
            for (char& cell : row) cell = static_cast<char>('a' + test::rand_int(0, 2));
        set<string> unique;
        for (int i = test::rand_int(1, 25); i > 0; --i) unique.insert(random_word(6, 3));
        const vector<string> words(unique.begin(), unique.end());
        CHECK_EQ(solve(board, words), brute(board, words));
    }
    // An all-'a' board with near-miss words defeats searches without pruning.
    const Board uniform(12, vector<char>(12, 'a'));
    set<string> unique;
    while (unique.size() < 30000) unique.insert(string(test::rand_int(4, 6), 'a') + random_word(4, 26));
    vector<string> found;
    const double ms = test::elapsed_ms([&] { found = solve(uniform, {unique.begin(), unique.end()}); });
    for (const string& word : found) CHECK(word.find_first_not_of('a') == string::npos);
    CHECK_FAST(ms, 2000);
    return test::finish("0212");
}
