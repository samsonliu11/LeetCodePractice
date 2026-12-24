#include "test_util.h"

#include "../../C++/0037-sudoku-solver.cpp"

using Board = vector<vector<char>>;

static Board parse(const string& text) {
    Board board(9, vector<char>(9));
    for (int i = 0; i < 81; ++i) board[i / 9][i % 9] = text[i];
    return board;
}

static bool allowed(const Board& board, int cell, char digit) {
    for (int i = 0; i < 81; ++i)
        if (i != cell && board[i / 9][i % 9] == digit &&
            (i / 9 == cell / 9 || i % 9 == cell % 9 || (i / 27 == cell / 27 && i % 9 / 3 == cell % 9 / 3)))
            return false;
    return true;
}

// Counts completions, stopping at two.
static int completions(Board& board) {
    int best = -1, fewest = 10;
    for (int cell = 0; cell < 81; ++cell) {
        if (board[cell / 9][cell % 9] != '.') continue;
        int options = 0;
        for (char d = '1'; d <= '9'; ++d) options += allowed(board, cell, d);
        if (options < fewest) fewest = options, best = cell;
    }
    if (best < 0) return 1;
    int found = 0;
    for (char d = '1'; d <= '9' && found < 2; ++d) {
        if (!allowed(board, best, d)) continue;
        board[best / 9][best % 9] = d;
        found += completions(board);
        board[best / 9][best % 9] = '.';
    }
    return found;
}

int main() {
    Board example = parse("53..7....6..195....98....6.8...6...34..8.3..17...2...6.6....28....419..5....8..79");
    Solution().solveSudoku(example);
    CHECK(example == parse("534678912672195348198342567859761423426853791713924856961537284287419635345286179"));

    // Shuffled valid grids with cells removed while the solution stays unique.
    for (int round = 0; round < 12; ++round) {
        vector<int> digit(9), row, col;
        iota(digit.begin(), digit.end(), 0);
        shuffle(digit.begin(), digit.end(), test::rng());
        for (auto* line : {&row, &col}) {
            vector<int> band{0, 1, 2};
            shuffle(band.begin(), band.end(), test::rng());
            for (int b : band) {
                vector<int> inner{0, 1, 2};
                shuffle(inner.begin(), inner.end(), test::rng());
                for (int i : inner) line->push_back(3 * b + i);
            }
        }
        Board full(9, vector<char>(9));
        for (int r = 0; r < 9; ++r)
            for (int c = 0; c < 9; ++c) full[r][c] = '1' + digit[(row[r] * 3 + row[r] / 3 + col[c]) % 9];
        Board puzzle = full;
        for (int attempt = 0; attempt < 60; ++attempt) {
            char& cell = puzzle[test::rand_int(0, 8)][test::rand_int(0, 8)];
            const char saved = exchange(cell, '.');
            if (completions(puzzle) != 1) cell = saved;
        }
        Solution().solveSudoku(puzzle);
        CHECK(puzzle == full);
    }
    // A 17-clue puzzle that is slow for row-by-row backtracking.
    Board hard = parse("..............3.85..1.2.......5.7.....4...1...9.......5......73..2.1........4...9");
    CHECK_FAST(test::elapsed_ms([&] { Solution().solveSudoku(hard); }), 2000);
    CHECK(hard == parse("987654321246173985351928746128537694634892157795461832519286473472319568863745219"));
    return test::finish("0037");
}
